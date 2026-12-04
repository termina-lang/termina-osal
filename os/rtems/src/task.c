
#include <termina.h>

#include <termina/shared/task.h>

#include <termina/os/rtems/name.h>
#include <termina/os/rtems/core.h>
#include <termina/os/rtems/task.h>

#include <rtems.h>


typedef struct {

    rtems_id rtems_task_id;

} termina__rtems__task_t;

termina__rtems__task_t termina__rtems__task_object_table[TERMINA__SHARED__TASK_TABLE_SIZE];

termina__id_t termina__rtems__task__find_task(const rtems_id rtems_task_id) {

    termina__id_t task_id = TERMINA__ID__INVALID;

    for (termina__id_t i = 0U;
         (i < TERMINA__SHARED__TASK_TABLE_SIZE) && (TERMINA__ID__INVALID == task_id);
         i = i + 1U) {
        if (rtems_task_id == termina__rtems__task_object_table[i].rtems_task_id) {
            task_id = i;
        }
    }

    return task_id;

}

static inline termina__rtems__task_t * termina__rtems__task__get_task(const termina__id_t task_id) {
    return &termina__rtems__task_object_table[task_id];
}

/**
 * \brief Array used to generate the names of the tasks that are
 *        created.
 */
static int8_t ntask_name[5]  = "0000";

static rtems_task termina__rtems__task__entry (rtems_task_argument arg) {

    termina__id_t * task_id = (termina__id_t *)arg;

    termina__shared__task_t * task = termina__shared__task__get_task(*task_id);

    // This function call shall never return
    task->entry(task->arg);

    return;

}

void termina__os__task__init(const termina__id_t task_id,
                             termina__error_code_t * const status) {

    *status = termina__error__none;

    termina__shared__task_t * task = termina__shared__task__get_task(task_id);
    termina__rtems__task_t * rtems_task = termina__rtems__task__get_task(task_id);

    rtems_name name;                        
                                            
    NEXT_OBJECT_NAME(ntask_name[0], ntask_name[1], ntask_name[2],
            ntask_name[3]);
    name = rtems_build_name(ntask_name[0], ntask_name[1], ntask_name[2],
                            ntask_name[3]);

    if (rtems_task_create(name, task->priority, task->stack_size, 
                          RTEMS_DEFAULT_MODES, RTEMS_DEFAULT_ATTRIBUTES,
                          &rtems_task->rtems_task_id) != RTEMS_SUCCESSFUL) {

        *status = termina__error__os_failure;

    }

#if defined(RTEMS_SMP)

    // The task is created in the scheduler of Init (core 0). It moves to the
    // scheduler of its core while still dormant, so that it never runs on
    // another core. Scheduler n owns processor n (main.c).
    if (termina__error__none == *status) {

        rtems_id scheduler_id;

        if (rtems_scheduler_ident_by_processor(task->core, &scheduler_id)
            != RTEMS_SUCCESSFUL) {

            *status = termina__error__os_failure;

        } else if (rtems_task_set_scheduler(rtems_task->rtems_task_id, scheduler_id,
                                            task->priority) != RTEMS_SUCCESSFUL) {

            *status = termina__error__os_failure;

        }

    }

#endif

    // Dormant until termina__app__start starts it
    return;
}

/**
 * \brief Starts one task that termina__os__task__init created.
 */
static void termina__rtems__task__start(const termina__id_t task_id,
                                        termina__error_code_t * const status) {

    termina__shared__task_t * task = termina__shared__task__get_task(task_id);
    termina__rtems__task_t * rtems_task = termina__rtems__task__get_task(task_id);

    if (rtems_task_start(rtems_task->rtems_task_id, 
                         termina__rtems__task__entry, 
                         (rtems_task_argument)&task->task_id) != RTEMS_SUCCESSFUL) {

        *status = termina__error__os_failure;

    }

}

/**
 * \brief Starts a task on the calling core, its own: no inter-processor
 *        interrupt, and the task does not run yet, since the helper of the
 *        core (or Init on core 0) holds it at the highest priority (core.c).
 */
static void termina__rtems__task__start_on_core(void * const arg,
                                                termina__error_code_t * const status) {

    *status = termina__error__none;

    termina__rtems__task__start(*(const termina__id_t *)arg, status);

}

void termina__os__task__start_all(termina__error_code_t * const status) {

    *status = termina__error__none;

#if (TERMINA__APP_CONFIG__TASKS > 0)

    // Nothing runs before Init ends, so the order does not decide which task
    // runs first on a core: its scheduler takes the highest priority. By
    // identifier, so that the tasks of the same priority begin in that order
    for (termina__id_t task_id = 0U;
         (task_id < TERMINA__APP_CONFIG__TASKS) && (termina__error__none == *status);
         task_id = task_id + 1U) {

#if defined(RTEMS_SMP)
        termina__rtems__core__run(termina__shared__task__get_task(task_id)->core,
                                  termina__rtems__task__start_on_core, &task_id, status);
#else
        termina__rtems__task__start_on_core(&task_id, status);
#endif

    }

#endif

    return;

}
