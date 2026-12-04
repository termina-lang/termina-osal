
#include <rtems.h>

#include <termina.h>
#include <termina/shared/exec.h>
#include <termina/os/rtems/except.h>
#include <termina/os/rtems/core.h>

#define TERMINA__APP_CONFIG__MESSAGE_QUEUE_BUFFER CONFIGURE_MESSAGE_BUFFERS_FOR_QUEUE

// Init, and on SMP the helper of each core but core 0 (core.c)
#define CONFIGURE_MAXIMUM_TASKS (TERMINA__APP_CONFIG__TASKS + CORES_NUM)
#define CONFIGURE_MAXIMUM_MESSAGE_QUEUES (TERMINA__APP_CONFIG__MESSAGE_QUEUES)
#define CONFIGURE_MAXIMUM_TIMERS (TERMINA__APP_CONFIG__PERIODIC_TIMERS)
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

// Fatal errors of RTEMS enter the fatal path of the runtime
#define CONFIGURE_INITIAL_EXTENSIONS \
    { .fatal = termina__rtems__except__fatal_extension }

// The number of cores is the one of the platform, CORES_NUM of its platform.h
// (checked in shared/include/termina/shared/task.h). RTEMS_SMP comes from the
// board support package the platform links, which must be the SMP one when
// the platform has more than one core.
#if (CORES_NUM > 1U) && !defined(RTEMS_SMP)
#error "More than one core requires an RTEMS kernel built with SMP"
#endif

#if defined(RTEMS_SMP)

// Partitioned scheduling: one Priority SMP scheduler per core, each owning
// only its own processor. Scheduler n always owns processor n, and every
// processor is mandatory, so RTEMS stops at boot with
// SMP_FATAL_MANDATORY_PROCESSOR_NOT_PRESENT when one is missing.
#define CONFIGURE_MAXIMUM_PROCESSORS CORES_NUM

#define CONFIGURE_SCHEDULER_PRIORITY_SMP

#include <rtems/scheduler.h>

// What each core needs: a scheduler instance (its ready queues), its entry in
// the scheduler table and the assignment of its processor. The table and the
// assignments are array initializers in confdefs, so each entry may end with a
// comma.
#define TERMINA__RTEMS__CORE_INSTANCE(n) \
    RTEMS_SCHEDULER_PRIORITY_SMP(termina_core_##n, TERMINA__TASK__NUMBER_OF_PRIORITIES);
#define TERMINA__RTEMS__CORE_ENTRY(n) \
    RTEMS_SCHEDULER_TABLE_PRIORITY_SMP(termina_core_##n, rtems_build_name('C', 'O', 'R', '0' + (n))),
#define TERMINA__RTEMS__CORE_ASSIGN(n) \
    RTEMS_SCHEDULER_ASSIGN(n, RTEMS_SCHEDULER_ASSIGN_PROCESSOR_MANDATORY),

// The cores of the application, one line per supported count
#if (CORES_NUM == 1U)
#define TERMINA__RTEMS__FOR_EACH_CORE(X) X(0)
#elif (CORES_NUM == 2U)
#define TERMINA__RTEMS__FOR_EACH_CORE(X) X(0) X(1)
#elif (CORES_NUM == 3U)
#define TERMINA__RTEMS__FOR_EACH_CORE(X) X(0) X(1) X(2)
#elif (CORES_NUM == 4U)
#define TERMINA__RTEMS__FOR_EACH_CORE(X) X(0) X(1) X(2) X(3)
#elif (CORES_NUM == 5U)
#define TERMINA__RTEMS__FOR_EACH_CORE(X) X(0) X(1) X(2) X(3) X(4)
#elif (CORES_NUM == 6U)
#define TERMINA__RTEMS__FOR_EACH_CORE(X) X(0) X(1) X(2) X(3) X(4) X(5)
#elif (CORES_NUM == 7U)
#define TERMINA__RTEMS__FOR_EACH_CORE(X) X(0) X(1) X(2) X(3) X(4) X(5) X(6)
#elif (CORES_NUM == 8U)
#define TERMINA__RTEMS__FOR_EACH_CORE(X) X(0) X(1) X(2) X(3) X(4) X(5) X(6) X(7)
#else
#error "The RTEMS back-end supports up to 8 cores"
#endif

TERMINA__RTEMS__FOR_EACH_CORE(TERMINA__RTEMS__CORE_INSTANCE)

#define CONFIGURE_SCHEDULER_TABLE_ENTRIES \
    TERMINA__RTEMS__FOR_EACH_CORE(TERMINA__RTEMS__CORE_ENTRY)

#define CONFIGURE_SCHEDULER_ASSIGNMENTS \
    TERMINA__RTEMS__FOR_EACH_CORE(TERMINA__RTEMS__CORE_ASSIGN)

#endif

#define CONFIGURE_INIT

#include <rtems/confdefs.h>

rtems_task Init(rtems_task_argument _ignored) {

    termina__error_code_t status = termina__error__none;

    (void)_ignored;

#if defined(RTEMS_SMP)
    // Before anything else: from here on each core but core 0 is held by its
    // helper, which also runs what must be done on that core (core.c). Init
    // stays on core 0
    termina__rtems__core__start_helpers(&status);

    if (termina__error__none == status)
#endif
    {

        termina__app__init(&status);

    }

    // Every task is created: each one is started on its core now, and none
    // runs until the release below (Init and the helpers hold the cores)
    if (termina__error__none == status) {

        termina__app__start(&status);

    }

    if (termina__error__none != status) {

        // As in any exception: the tasks already started stop before the end
        termina__os__exec__quiesce();

        termina__exec__reboot();

    }

#if defined(RTEMS_SMP)
    // Every core starts at once with its highest-priority task: the helpers
    // leave their cores, and core 0 is free once Init deletes itself. On a
    // failure they are never released: the quiesce parks them, with any
    // task already started, so no task of the application runs
    termina__rtems__core__release();
#endif

    rtems_task_delete(RTEMS_SELF);

}
