#ifndef CONFIG_H__
#define CONFIG_H__

#define CDownlinkTask__timer 0

#define CGroundTask__timer 0

#define CHKTask__timer 0

#define CManagerTask__in_tc_channel 0

#define CVerdictTask__end_timer 0

#define downlink_timer__emitter_id 0
#define end_timer__emitter_id 1
#define fpga_0_irq__emitter_id 2
#define ground_timer__emitter_id 3
#define hk_timer__emitter_id 4

#define ground_checker__mutex_id 0
#define hk_subsystem__mutex_id 1
#define tm_store__mutex_id 2

#define ground_checker__mutex_core 1
#define hk_subsystem__mutex_core 0
#define tm_store__mutex_core 0

#define tc_pool__irq_lock_id 0

#define downlink_task__task_id 0
#define ground_task__task_id 1
#define hk_task__task_id 2
#define manager_task__task_id 3
#define verdict_task__task_id 4

#define downlink_task__core 1
#define ground_task__core 1
#define hk_task__core 1
#define manager_task__core 0
#define verdict_task__core 1

#define tc_receiver__handler_id 0

#define verdict_task__task_msg_queue_id 0
#define manager_task__task_msg_queue_id 1
#define hk_task__task_msg_queue_id 2
#define ground_task__task_msg_queue_id 3
#define downlink_task__task_msg_queue_id 4
#define downlink_task__timer__sink_msg_queue_id 5
#define ground_task__timer__sink_msg_queue_id 6
#define hk_task__timer__sink_msg_queue_id 7
#define verdict_task__end_timer__sink_msg_queue_id 8
#define tc_channel__channel_msg_queue_id 9

#define tc_pool__pool_id 0

#define downlink_timer__timer_id 0
#define end_timer__timer_id 1
#define ground_timer__timer_id 2
#define hk_timer__timer_id 3

// Core of each interrupt, indexed by vector, and of each periodic timer,
// indexed by timer id
#define TERMINA__APP_CONFIG__INTERRUPT_CORES { [61] = 0U }

#define TERMINA__APP_CONFIG__PERIODIC_TIMER_CORES { 1U, 1U, 1U, 1U }

#define TERMINA__APP_CONFIG__CORES 2

#define TERMINA__APP_CONFIG__POOLS 1

#define TERMINA__APP_CONFIG__TASKS 5

#define TERMINA__APP_CONFIG__PERIODIC_TIMERS 4

#define TERMINA__APP_CONFIG__MUTEXES 3

#define TERMINA__APP_CONFIG__IRQ_LOCKS 1

#define TERMINA__APP_CONFIG__MESSAGE_QUEUES 10

#define TERMINA__APP_CONFIG__MESSAGE_BUFFER_MEMORY (  \
        TERMINA__APP_CONFIG__MESSAGE_QUEUE_BUFFER( \
            1U, \
            sizeof(termina__event_t) \
        ) \
    + \
        TERMINA__APP_CONFIG__MESSAGE_QUEUE_BUFFER( \
            4U, \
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
    + \
        TERMINA__APP_CONFIG__MESSAGE_QUEUE_BUFFER( \
            4U, \
            sizeof(termina__box_t) \
        ) \
    )

#define TERMINA__TIME__MICROSECONDS_PER_TICK 10000U

#define TERMINA__INTERRUPT__NUMBER_OF_INTERRUPTS 93

#endif
