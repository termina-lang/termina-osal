
#include <termina.h>

#include <termina/shared/task.h>

#include <termina/os/rtems/name.h>
#include <termina/os/rtems/task.h>

#include <rtems.h>

#include <stdbool.h>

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

#if defined(RTEMS_SMP)

void termina__rtems__task__move_self(const termina__core_t core,
                                     termina__error_code_t * const status) {

    rtems_id scheduler_id;
    rtems_task_priority priority;

    *status = termina__error__none;
    
    // Only change if the target core differs from the current one
    if (rtems_scheduler_get_processor() != core) {
        
        // The priority is kept: RTEMS_CURRENT_PRIORITY only reads it. The task
        // moves before rtems_task_set_scheduler returns, so it continues on core.
        if (rtems_scheduler_ident_by_processor(core, &scheduler_id) != RTEMS_SUCCESSFUL) {

            *status = termina__error__os_failure;

        } else if (rtems_task_set_priority(RTEMS_SELF, RTEMS_CURRENT_PRIORITY, &priority)
                != RTEMS_SUCCESSFUL) {

            *status = termina__error__os_failure;

        } else if (rtems_task_set_scheduler(RTEMS_SELF, scheduler_id, priority)
                != RTEMS_SUCCESSFUL) {

            *status = termina__error__os_failure;

        } else if (rtems_scheduler_get_processor() != core) {

            *status = termina__error__os_failure;

        }
    }

}

#endif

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

void termina__os__task__start_all(termina__error_code_t * const status) {

    *status = termina__error__none;

#if (TERMINA__APP_CONFIG__TASKS > 0)

    bool checked[TERMINA__SHARED__TASK_TABLE_SIZE] = { false };
    // Every element is written below, before it is read
    termina__id_t order[TERMINA__SHARED__TASK_TABLE_SIZE];

    // The order first, so that the starts below follow each other with
    // nothing in between. The highest priority first (1 is the highest): on
    // each core, the first task to run is its most urgent one. Tasks of the
    // same priority keep the order of their identifiers.
    for (termina__id_t n = 0U; n < TERMINA__APP_CONFIG__TASKS; n = n + 1U) {

        termina__id_t next = TERMINA__ID__INVALID;

        for (termina__id_t i = 0U; i < TERMINA__APP_CONFIG__TASKS; i = i + 1U) {
            if ((!checked[i])
                && ((TERMINA__ID__INVALID == next)
                    || (termina__shared__task__get_priority(i)
                        < termina__shared__task__get_priority(next)))) {
                next = i;
            }
        }

        checked[next] = true;
        order[n] = next;

    }

    for (termina__id_t n = 0U;
         (n < TERMINA__APP_CONFIG__TASKS) && (termina__error__none == *status);
         n = n + 1U) {

        termina__rtems__task__start(order[n], status);

    }

#endif

    return;

}
