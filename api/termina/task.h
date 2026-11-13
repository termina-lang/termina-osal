#ifndef TERMINA__TASK_H__
#define TERMINA__TASK_H__

#include <stdint.h>

#include <termina/types.h>

/* Priorities of the application tasks: 0 is reserved for the runtime and
   255 for the idle task. */
#define TERMINA__TASK__MAXIMUM_PRIORITY 1U
#define TERMINA__TASK__MINIMUM_PRIORITY 254U
#define TERMINA__TASK__IDLE_PRIORITY 255U
#define TERMINA__TASK__NUMBER_OF_PRIORITIES (TERMINA__TASK__IDLE_PRIORITY + 1U)

/**
 * \brief Type of the task priority.
 */
typedef uint32_t termina__task_prio_t;

/**
 * \brief Type of the task entry function.
 */
typedef void (*termina__task_entry_t)(void * const);

/**
 * \brief Initializes a task.
 *
 * @param[in]   task_id  the identifier of the task. 
 * @param[in]   core     the core the task runs on (0 without SMP).
 * @param[out]  status   Success if OK or an error otherwise.
 */
void termina__task__init(const termina__id_t task_id,
                          const termina__task_prio_t priority,
                          const size_t stack_size,
                          termina__task_entry_t entry,
                          void * arg,
                          const termina__core_t core,
                          termina__error_code_t * const status);

/**
 * \brief Starts every task that termina__app__init created, the way the
 *        operating system needs (termina__os__task__start_all). On RTEMS the
 *        highest priority starts first, so that the first task to run on each
 *        core is its most urgent one.
 *
 * The main function of every operating system calls it once, right after
 * termina__app__init succeeds. On FreeRTOS it does not return when the tasks
 * start.
 *
 * @param[out]  status   Success if OK or an error otherwise.
 */
void termina__app__start(termina__error_code_t * const status);

#endif // TERMINA__TASK_H__
