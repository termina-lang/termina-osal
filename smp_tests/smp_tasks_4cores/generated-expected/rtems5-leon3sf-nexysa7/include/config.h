#ifndef CONFIG_H__
#define CONFIG_H__

#define CIdle__timer 0

#define CRingFirst__timer 0

#define CRingLast__value_in 0

#define CRingMiddle__value_in 0

#define idle_1_timer__emitter_id 0
#define idle_3_timer__emitter_id 1
#define ring_timer__emitter_id 2

#define a_idle_3__task_id 0
#define b_idle_1__task_id 1
#define ring_0__task_id 2
#define ring_1__task_id 3
#define ring_2__task_id 4
#define ring_3__task_id 5

#define a_idle_3__core 3
#define b_idle_1__core 1
#define ring_0__core 0
#define ring_1__core 1
#define ring_2__core 2
#define ring_3__core 3

#define ring_3__task_msg_queue_id 0
#define ring_2__task_msg_queue_id 1
#define ring_1__task_msg_queue_id 2
#define ring_0__task_msg_queue_id 3
#define b_idle_1__task_msg_queue_id 4
#define a_idle_3__task_msg_queue_id 5
#define a_idle_3__timer__sink_msg_queue_id 6
#define b_idle_1__timer__sink_msg_queue_id 7
#define ring_0__timer__sink_msg_queue_id 8
#define ring_23__channel_msg_queue_id 9
#define ring_12__channel_msg_queue_id 10
#define ring_01__channel_msg_queue_id 11

#define idle_1_timer__timer_id 0
#define idle_3_timer__timer_id 1
#define ring_timer__timer_id 2

// Core of each periodic timer, indexed by timer id
#define TERMINA__APP_CONFIG__PERIODIC_TIMER_CORES { 1U, 3U, 0U }

#define TERMINA__APP_CONFIG__CORES 4

#define TERMINA__APP_CONFIG__POOLS 0

#define TERMINA__APP_CONFIG__TASKS 6

#define TERMINA__APP_CONFIG__PERIODIC_TIMERS 3

#define TERMINA__APP_CONFIG__MUTEXES 0

#define TERMINA__APP_CONFIG__IRQ_LOCKS 0

#define TERMINA__APP_CONFIG__MESSAGE_QUEUES 12

#define TERMINA__APP_CONFIG__MESSAGE_BUFFER_MEMORY (  \
        TERMINA__APP_CONFIG__MESSAGE_QUEUE_BUFFER( \
            4U, \
            sizeof(termina__event_t) \
        ) \
    + \
        TERMINA__APP_CONFIG__MESSAGE_QUEUE_BUFFER( \
            4U, \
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
            4U, \
            sizeof(uint32_t) \
        ) \
    + \
        TERMINA__APP_CONFIG__MESSAGE_QUEUE_BUFFER( \
            4U, \
            sizeof(uint32_t) \
        ) \
    + \
        TERMINA__APP_CONFIG__MESSAGE_QUEUE_BUFFER( \
            4U, \
            sizeof(uint32_t) \
        ) \
    )

#define TERMINA__TIME__MICROSECONDS_PER_TICK 10000U

#define TERMINA__INTERRUPT__NUMBER_OF_INTERRUPTS 16

#endif
