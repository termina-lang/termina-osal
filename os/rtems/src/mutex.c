
#include <termina.h>

#include <termina/shared/task.h>
#include <termina/shared/mutex.h>

#include <termina/os/rtems/name.h>
#include <termina/os/rtems/task.h>

#include <rtems.h>

typedef struct {

    rtems_id rtems_mutex_id;

} termina__rtems__mutex_t;

static termina__rtems__mutex_t termina__rtems__mutex_object_table[TERMINA__SHARED__MUTEX_TABLE_SIZE];

static inline termina__rtems__mutex_t * termina__rtems__mutex__get_mutex(const termina__id_t mutex_id) {
    return &termina__rtems__mutex_object_table[mutex_id];
}

/**
 * \brief Array used to generate the names of the mutexes that are
 *        created.
 */
static int8_t nmutex_name[5]  = "0000";

/**
 * \brief Priority ceiling mutex, used by the tasks of a single core. On SMP,
 *        RTEMS binds it for good to the scheduler of the task that creates
 *        it, so Init creates it from the core of its users.
 */
static void termina__rtems__mutex__init__ceiling(const rtems_name name,
                                                 const termina__shared__mutex_t * const mutex,
                                                 termina__rtems__mutex_t * const rtems_mutex,
                                                 termina__error_code_t * const status) {

#if defined(RTEMS_SMP)

    if (0U != mutex->core) {
        termina__rtems__task__move_self(mutex->core, status);
    }

    if ((termina__error__none == *status)
        && (rtems_semaphore_create(name, 1, RTEMS_BINARY_SEMAPHORE
                                   | RTEMS_PRIORITY
                                   | RTEMS_PRIORITY_CEILING,
                                   mutex->protocol.Ceiling._0,
                                   &rtems_mutex->rtems_mutex_id) != RTEMS_SUCCESSFUL)) {

        *status = termina__error__os_failure;
    }

    // Back to core 0, also after a failure
    if (0U != mutex->core) {
        termina__error_code_t back = termina__error__none;

        termina__rtems__task__move_self(0U, &back);

        if (termina__error__none == *status) {
            *status = back;
        }
    }

#else

    if (rtems_semaphore_create(name, 1, RTEMS_BINARY_SEMAPHORE
                               | RTEMS_PRIORITY
                               | RTEMS_PRIORITY_CEILING,
                               mutex->protocol.Ceiling._0,
                               &rtems_mutex->rtems_mutex_id) != RTEMS_SUCCESSFUL) {

        *status = termina__error__os_failure;
    }

#endif

}

/**
 * \brief MrsP mutex, shared by several cores: one ceiling per scheduler.
 *        Only exists on SMP.
 */
static void termina__rtems__mutex__init__mrsp(const rtems_name name,
                                              const termina__shared__mutex_t * const mutex,
                                              termina__rtems__mutex_t * const rtems_mutex,
                                              termina__error_code_t * const status) {

#if defined(RTEMS_SMP)

    // Created by Init on core 0, with the ceiling of core 0. RTEMS 6 requires
    // RTEMS_PRIORITY, RTEMS 5 accepts it.
    if (rtems_semaphore_create(name, 1, RTEMS_BINARY_SEMAPHORE
                               | RTEMS_PRIORITY
                               | RTEMS_MULTIPROCESSOR_RESOURCE_SHARING,
                               mutex->protocol.MrsP._0[0],
                               &rtems_mutex->rtems_mutex_id) != RTEMS_SUCCESSFUL) {

        *status = termina__error__os_failure;

    }

    // The ceiling of every other core: until it is set, it is priority 0,
    // the highest. Scheduler n owns processor n (main.c).
    for (termina__core_t core = 1U;
         (core < TERMINA__APP_CONFIG__CORES) && (termina__error__none == *status);
         core = core + 1U) {

        rtems_id scheduler_id;
        rtems_task_priority old_ceiling;

        if ((rtems_scheduler_ident_by_processor(core, &scheduler_id) != RTEMS_SUCCESSFUL)
            || (rtems_semaphore_set_priority(rtems_mutex->rtems_mutex_id, scheduler_id,
                                             mutex->protocol.MrsP._0[core],
                                             &old_ceiling) != RTEMS_SUCCESSFUL)) {

            *status = termina__error__os_failure;

        }

    }

#else

    (void)name;
    (void)mutex;
    (void)rtems_mutex;

    // Never reached: termina__mutex__init rejects MrsP with a single core
    *status = termina__error__os_failure;

#endif

}

void termina__os__mutex__init(const termina__id_t mutex_id,
                              termina__error_code_t * const status) {
    
    termina__shared__mutex_t * mutex = termina__shared__mutex__get_mutex(mutex_id);
    termina__rtems__mutex_t * rtems_mutex = termina__rtems__mutex__get_mutex(mutex_id);

    rtems_name name;                        
                                            
    NEXT_OBJECT_NAME(nmutex_name[0], nmutex_name[1], nmutex_name[2],
                     nmutex_name[3]);
    name = rtems_build_name(nmutex_name[0], nmutex_name[1], nmutex_name[2],
                            nmutex_name[3]);

    *status = termina__error__none;

    if (MutexProtocol__Ceiling == mutex->protocol._variant) {

        termina__rtems__mutex__init__ceiling(name, mutex, rtems_mutex, status);

    } else {

        termina__rtems__mutex__init__mrsp(name, mutex, rtems_mutex, status);

    }

    return;

}

void termina__os__mutex__lock(const termina__id_t mutex_id,
                              termina__error_code_t * const status) {
    
    termina__rtems__mutex_t * rtems_mutex = termina__rtems__mutex__get_mutex(mutex_id);

    *status = termina__error__none;

    rtems_status_code obtain_status = rtems_semaphore_obtain(rtems_mutex->rtems_mutex_id,
                                                             RTEMS_WAIT, RTEMS_NO_TIMEOUT);

    // RTEMS 5 reports a ceiling violation on a priority ceiling mutex as an
    // invalid priority.
    if (RTEMS_INVALID_PRIORITY == obtain_status) {

        *status = termina__error__ceiling_violated;

    } else if (RTEMS_SUCCESSFUL != obtain_status) {

        *status = termina__error__os_failure;

    } else {

        // The caller holds the mutex.

    }

    return;

}

void termina__os__mutex__unlock(const termina__id_t mutex_id,
                                termina__error_code_t * const status) {
    
    termina__rtems__mutex_t * rtems_mutex = termina__rtems__mutex__get_mutex(mutex_id);

    *status = termina__error__none;

    rtems_status_code release_status = rtems_semaphore_release(rtems_mutex->rtems_mutex_id);

    if (RTEMS_NOT_OWNER_OF_RESOURCE == release_status) {

        *status = termina__error__not_owner;

    } else if (RTEMS_SUCCESSFUL != release_status) {

        *status = termina__error__os_failure;

    } else {

        // The mutex is free or held by the next task.

    }

    return;

}
