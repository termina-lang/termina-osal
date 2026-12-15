
/**
 * @file
 * @ingroup termina__osal__os
 *
 * @brief Configuration of RTEMS for the application and initialization task.
 */

#include <rtems.h>

#include "config.h"

#include <termina.h>
#include <termina/os/rtems/except.h>

#if defined(TERMINA__TRACE)
#include <termina/os/rtems/trace.h>
#endif

#define TERMINA__APP_CONFIG__MESSAGE_QUEUE_BUFFER CONFIGURE_MESSAGE_BUFFERS_FOR_QUEUE

#define CONFIGURE_MAXIMUM_TASKS (TERMINA__APP_CONFIG__TASKS + 1)

#ifndef TERMINA__APP_CONFIG__TASK_STACK_MEMORY
#error "config.h must define TERMINA__APP_CONFIG__TASK_STACK_MEMORY"
#endif

// The minimum stack of every task, Init included, is already reserved; the extra is what the tasks of the application need above it
#define CONFIGURE_EXTRA_TASK_STACKS \
    (TERMINA__APP_CONFIG__TASK_STACK_MEMORY - (TERMINA__APP_CONFIG__TASKS * CONFIGURE_MINIMUM_TASK_STACK_SIZE))
#define CONFIGURE_MAXIMUM_MESSAGE_QUEUES (TERMINA__APP_CONFIG__MESSAGE_QUEUES)
#if defined(TERMINA__TRACE)
// One more timer writes the UPTIME items of the trace
#define CONFIGURE_MAXIMUM_TIMERS (TERMINA__APP_CONFIG__PERIODIC_TIMERS + 1)
#else
#define CONFIGURE_MAXIMUM_TIMERS (TERMINA__APP_CONFIG__PERIODIC_TIMERS)
#endif
#define CONFIGURE_MAXIMUM_SEMAPHORES (TERMINA__APP_CONFIG__MUTEXES)

#define CONFIGURE_MESSAGE_BUFFER_MEMORY TERMINA__APP_CONFIG__MESSAGE_BUFFER_MEMORY

#define CONFIGURE_APPLICATION_DOES_NOT_NEED_CONSOLE_DRIVER
#define CONFIGURE_APPLICATION_NEEDS_CLOCK_DRIVER
#define CONFIGURE_MICROSECONDS_PER_TICK (TERMINA__TIME__MICROSECONDS_PER_TICK)

#define CONFIGURE_RTEMS_INIT_TASKS_TABLE

// Only on RTEMS 6, whose stack checker takes the reporter of the OSAL
#if __RTEMS_MAJOR__ >= 6
#define CONFIGURE_STACK_CHECKER_ENABLED
#define CONFIGURE_STACK_CHECKER_REPORTER termina__rtems__except__stack_overflow
#endif

// Fatal errors of RTEMS enter the fatal path of the runtime, and in a traced
// build the thread switches are recorded
#if defined(TERMINA__TRACE)
#define CONFIGURE_INITIAL_EXTENSIONS \
    { .fatal = termina__rtems__except__fatal_extension, \
      .thread_switch = termina__rtems__trace__thread_switch }
#else
#define CONFIGURE_INITIAL_EXTENSIONS \
    { .fatal = termina__rtems__except__fatal_extension }
#endif

#define CONFIGURE_INIT

#include <rtems/confdefs.h>

/**
 * @brief Initialization task of RTEMS, which initializes the application and
 *        then deletes itself.
 *
 * If the initialization of the application fails, the system reboots.
 *
 * @param[in] _ignored  Unused.
 */
rtems_task Init(rtems_task_argument _ignored) {

    termina__error_code_t status = termina__error__none;

    (void)_ignored;

#if defined(TERMINA__TRACE)
    termina__rtems__trace__init(&status);
#endif

#if defined(TERMINA__TEST)
    termina__test__init();
#endif

    if (termina__error__none == status) {
        termina__app__init(&status);
    }

    if (termina__error__none != status) {

        termina__exec__reboot();

    }

    rtems_task_delete(RTEMS_SELF);

}
