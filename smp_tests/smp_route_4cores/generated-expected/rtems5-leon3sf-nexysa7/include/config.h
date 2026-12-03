#ifndef CONFIG_H__
#define CONFIG_H__

#define CChecker__timer 0

#define CRaiser__timer 0

#define checker_timer__emitter_id 0
#define irq_10__emitter_id 1
#define irq_11__emitter_id 2
#define irq_12__emitter_id 3
#define irq_13__emitter_id 4
#define raise_timer__emitter_id 5
#define tick_core_0_timer__emitter_id 6
#define tick_core_1_timer__emitter_id 7
#define tick_core_2_timer__emitter_id 8
#define tick_core_3_timer__emitter_id 9

#define checker_task__task_id 0
#define raiser_task__task_id 1

#define checker_task__core 2
#define raiser_task__core 0

#define irq_10_counter__irq_lock_id 0
#define irq_11_counter__irq_lock_id 1
#define irq_12_counter__irq_lock_id 2
#define irq_13_counter__irq_lock_id 3

#define irq_10_handler__handler_id 0
#define irq_11_handler__handler_id 1
#define irq_12_handler__handler_id 2
#define irq_13_handler__handler_id 3
#define tick_core_0_handler__handler_id 4
#define tick_core_1_handler__handler_id 5
#define tick_core_2_handler__handler_id 6
#define tick_core_3_handler__handler_id 7

#define raiser_task__task_msg_queue_id 0
#define checker_task__task_msg_queue_id 1
#define checker_task__timer__sink_msg_queue_id 2
#define raiser_task__timer__sink_msg_queue_id 3

#define checker_timer__timer_id 0
#define raise_timer__timer_id 1
#define tick_core_0_timer__timer_id 2
#define tick_core_1_timer__timer_id 3
#define tick_core_2_timer__timer_id 4
#define tick_core_3_timer__timer_id 5

// Core of each interrupt, indexed by vector, and of each periodic timer,
// indexed by timer id
#define TERMINA__APP_CONFIG__INTERRUPT_CORES { [10] = 3U, [11] = 2U, [12] = 1U, [13] = 0U }

#define TERMINA__APP_CONFIG__PERIODIC_TIMER_CORES { 2U, 0U, 0U, 1U, 2U, 3U }

#define TERMINA__APP_CONFIG__CORES 4

#define TERMINA__APP_CONFIG__POOLS 0

#define TERMINA__APP_CONFIG__TASKS 2

#define TERMINA__APP_CONFIG__PERIODIC_TIMERS 6

#define TERMINA__APP_CONFIG__MUTEXES 0

#define TERMINA__APP_CONFIG__IRQ_LOCKS 4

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

#define TERMINA__INTERRUPT__NUMBER_OF_INTERRUPTS 16

#endif
