#include <termina.h>

#include <termina/os/rtems/core.h>

#include <rtems.h>

#if defined(RTEMS_SMP)

#include <rtems/counter.h>

#include <stdatomic.h>
#include <stdbool.h>

/**
 * \brief How long Init waits for a helper to answer. A request takes
 *        microseconds: past this, the helper's core is stuck or never
 *        started.
 */
#define TERMINA__RTEMS__CORE__TIMEOUT_NS 10000000U

enum {
    TERMINA__RTEMS__CORE__IDLE = 0U,   //!< nothing to do
    TERMINA__RTEMS__CORE__REQUESTED,   //!< Init wrote fn and arg
    TERMINA__RTEMS__CORE__DONE         //!< the helper ran fn, status is valid
};

/**
 * \brief What Init asks a core to run. Core 0 does not use its own: Init runs
 *        there.
 */
typedef struct {

    termina__rtems__core__fn_t fn;

    void * arg;

    termina__error_code_t status;

    atomic_uint state;

} termina__rtems__core__slot_t;

static termina__rtems__core__slot_t termina__rtems__core__slots[CORES_NUM];

//! Set once by Init: every helper leaves its core
static atomic_bool termina__rtems__core__released = false;

/**
 * \brief The helper of a secondary core: it holds the core until the release
 *        and runs what Init asks for meanwhile.
 */
static rtems_task termina__rtems__core__helper(rtems_task_argument arg) {

    termina__rtems__core__slot_t * const slot = &termina__rtems__core__slots[arg];

    while (!atomic_load_explicit(&termina__rtems__core__released,
                                 memory_order_acquire)) {

        if (TERMINA__RTEMS__CORE__REQUESTED
            == atomic_load_explicit(&slot->state, memory_order_acquire)) {

            // fn and arg were written before the state: the acquire above
            // makes them visible here
            slot->fn(slot->arg, &slot->status);

            // The release makes what fn wrote (an RTEMS identifier in a table
            // of the OSAL, the status) visible to Init
            atomic_store_explicit(&slot->state, TERMINA__RTEMS__CORE__DONE,
                                  memory_order_release);

        }

    }

    // On its own core: no inter-processor interrupt. The scheduler then runs
    // the highest-priority task of this core
    (void)rtems_task_delete(RTEMS_SELF);

}

void termina__rtems__core__start_helpers(termina__error_code_t * const status) {

    *status = termina__error__none;

    for (termina__core_t core = 1U;
         (core < CORES_NUM) && (termina__error__none == *status);
         core = core + 1U) {

        rtems_id task_id;
        rtems_id scheduler_id;

        atomic_init(&termina__rtems__core__slots[core].state,
                    TERMINA__RTEMS__CORE__IDLE);

        if (rtems_task_create(rtems_build_name('H', 'L', 'P', (char)('0' + core)),
                              TERMINA__TASK__MAXIMUM_PRIORITY,
                              RTEMS_MINIMUM_STACK_SIZE,
                              RTEMS_DEFAULT_MODES, RTEMS_DEFAULT_ATTRIBUTES,
                              &task_id) != RTEMS_SUCCESSFUL) {

            *status = termina__error__os_failure;

        // Moved while dormant, as the tasks of the application: no
        // inter-processor interrupt. Scheduler n owns processor n (main.c)
        } else if ((rtems_scheduler_ident_by_processor(core, &scheduler_id)
                    != RTEMS_SUCCESSFUL)
                   || (rtems_task_set_scheduler(task_id, scheduler_id,
                                                TERMINA__TASK__MAXIMUM_PRIORITY)
                       != RTEMS_SUCCESSFUL)) {

            *status = termina__error__os_failure;

        } else if (rtems_task_start(task_id, termina__rtems__core__helper,
                                    (rtems_task_argument)core)
                   != RTEMS_SUCCESSFUL) {

            *status = termina__error__os_failure;

        }

    }

}

void termina__rtems__core__run(const termina__core_t core,
                               const termina__rtems__core__fn_t fn,
                               void * const arg,
                               termina__error_code_t * const status) {

    if (0U == core) {

        // Init runs on core 0
        fn(arg, status);

    } else if (core >= CORES_NUM) {

        *status = termina__error__invalid_id;

    } else {

        termina__rtems__core__slot_t * const slot = &termina__rtems__core__slots[core];
        const rtems_counter_ticks limit =
            rtems_counter_nanoseconds_to_ticks(TERMINA__RTEMS__CORE__TIMEOUT_NS);
        const rtems_counter_ticks start = rtems_counter_read();
        bool done = false;

        slot->fn = fn;
        slot->arg = arg;
        atomic_store_explicit(&slot->state, TERMINA__RTEMS__CORE__REQUESTED,
                              memory_order_release);

        // No interrupt and no context switch: the helper sees the store
        // through the cache and answers the same way
        while ((!done)
               && (rtems_counter_difference(rtems_counter_read(), start) < limit)) {
            done = (TERMINA__RTEMS__CORE__DONE
                    == atomic_load_explicit(&slot->state, memory_order_acquire));
        }

        if (done) {

            *status = slot->status;
            atomic_store_explicit(&slot->state, TERMINA__RTEMS__CORE__IDLE,
                                  memory_order_relaxed);

        } else {

            // The core is stuck or never started: Init ends the system. The
            // slot stays as it is
            *status = termina__error__os_failure;

        }

    }

}

void termina__rtems__core__release(void) {

    atomic_store_explicit(&termina__rtems__core__released, true,
                          memory_order_release);

}

#endif
