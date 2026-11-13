
#include <termina.h>

#include <termina/shared/task.h>

#include <termina/os/freertos10/name.h>
#include <termina/os/freertos10/priority.h>

#include <FreeRTOS.h>
#include "task.h"

#include <termina/os/freertos10/task.h>


typedef struct {

    TaskHandle_t freertos_task_id;

} termina__freertos__task_t;

termina__freertos__task_t termina__freertos__task_object_table[TERMINA__SHARED__TASK_TABLE_SIZE];

termina__id_t termina__freertos__task__find_task(const TaskHandle_t handle) {

    termina__id_t task_id = TERMINA__ID__INVALID;

    for (termina__id_t i = 0U;
         (i < TERMINA__SHARED__TASK_TABLE_SIZE) && (TERMINA__ID__INVALID == task_id);
         i = i + 1U) {
        if (handle == termina__freertos__task_object_table[i].freertos_task_id) {
            task_id = i;
        }
    }

    return task_id;

}

static inline termina__freertos__task_t * termina__freertos__task__get_task(const termina__id_t task_id) {
    return &termina__freertos__task_object_table[task_id];
}

/**
 * \brief Array used to generate the names of the tasks that are
 *        created.
 */
static char ntask_name[5]  = "0000";

static void termina__freertos__task__entry (void * arg) {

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
    termina__freertos__task_t * freertos_task = termina__freertos__task__get_task(task_id);
                                            
    NEXT_OBJECT_NAME(ntask_name[0], ntask_name[1], ntask_name[2],
            ntask_name[3]);

    UBaseType_t task_priority = termina__freertos__task__priority_to_freertos(task->priority);

    size_t stack_size_in_words = task->stack_size / sizeof(StackType_t);

    // Consider the case where the stack size is not multiple of StackType_t
    if (task->stack_size % sizeof(StackType_t) != 0) {
        stack_size_in_words = stack_size_in_words + 1;
    }

    if (xTaskCreate(termina__freertos__task__entry, ntask_name,
            stack_size_in_words,
            task->arg, task_priority,
            &freertos_task->freertos_task_id) != pdPASS) {
        
        *status = termina__error__os_failure;

    }

    return;
}

void termina__os__task__start_all(termina__error_code_t * const status) {

    // Every task is ready since xTaskCreate: the scheduler starts them all at
    // once, the highest priority first, so no order is needed. It only returns
    // if it could not start.
    vTaskStartScheduler();

    *status = termina__error__os_failure;

}

