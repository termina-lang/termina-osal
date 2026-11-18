#ifndef CONFIG_H__
#define CONFIG_H__

#define CChecker__timer 0

#define CRaiser__timer 0

#define checker_timer__emitter_id 0
#define fpga_0_irq__emitter_id 1
#define fpga_1_irq__emitter_id 2
#define raise_timer__emitter_id 3
#define tick_core_0_timer__emitter_id 4
#define tick_core_1_timer__emitter_id 5

#define checker_task__task_id 0
#define raiser_task__task_id 1

#define irq_core_0_handler__handler_id 0
#define irq_core_1_handler__handler_id 1
#define tick_core_0_handler__handler_id 2
#define tick_core_1_handler__handler_id 3

#define raiser_task__task_msg_queue_id 0
#define checker_task__task_msg_queue_id 1
#define checker_task__timer__sink_msg_queue_id 2
#define raiser_task__timer__sink_msg_queue_id 3

#define checker_timer__timer_id 0
#define raise_timer__timer_id 1
#define tick_core_0_timer__timer_id 2
#define tick_core_1_timer__timer_id 3

#define TERMINA__APP_CONFIG__POOLS 0

#define TERMINA__APP_CONFIG__TASKS 2

#define TERMINA__APP_CONFIG__PERIODIC_TIMERS 4

#define TERMINA__APP_CONFIG__MUTEXES 0

#define TERMINA__APP_CONFIG__MESSAGE_QUEUES 4

#define TERMINA__APP_CONFIG__MESSAGE_BUFFER_MEMORY (  \
        TERMINA__APP_CONFIG__MESSAGE_QUEUE_BUFFER( \
            1U, \
            sizeof(termina__event_t) \
        ) \
    + \
        TERMINA__APP_CONFIG__MESSAGE_QUEUE_BUFFER( \
            1U, \
            sizeof(termina__event_t) \
        ) \
    + \
        TERMINA__APP_CONFIG__MESSAGE_QUEUE_BUFFER( \
            1U, \
            sizeof(TimeVal) \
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
