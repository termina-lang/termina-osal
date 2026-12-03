#ifndef CONFIG_H__
#define CONFIG_H__

#define CBoot__timer 0

#define boot_timer__emitter_id 0

#define boot_task__task_id 0

#define boot_task__core 0

#define boot_task__task_msg_queue_id 0
#define boot_task__timer__sink_msg_queue_id 1

#define boot_timer__timer_id 0

// Core of each periodic timer, indexed by timer id
#define TERMINA__APP_CONFIG__PERIODIC_TIMER_CORES { 0U }

#define TERMINA__APP_CONFIG__CORES 2

#define TERMINA__APP_CONFIG__POOLS 0

#define TERMINA__APP_CONFIG__TASKS 1

#define TERMINA__APP_CONFIG__PERIODIC_TIMERS 1

#define TERMINA__APP_CONFIG__MUTEXES 0

#define TERMINA__APP_CONFIG__IRQ_LOCKS 0

#define TERMINA__APP_CONFIG__MESSAGE_QUEUES 2

#define TERMINA__APP_CONFIG__MESSAGE_BUFFER_MEMORY (  \
        TERMINA__APP_CONFIG__MESSAGE_QUEUE_BUFFER( \
            1U, \
            sizeof(termina__event_t) \
        ) \
    + \
        TERMINA__APP_CONFIG__MESSAGE_QUEUE_BUFFER( \
            1U, \
            sizeof(TimeVal) \
        ) \
    )

#define TERMINA__TIME__MICROSECONDS_PER_TICK 10000U

#define TERMINA__INTERRUPT__NUMBER_OF_INTERRUPTS 93

#endif
