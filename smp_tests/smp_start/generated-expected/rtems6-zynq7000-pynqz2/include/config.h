#ifndef CONFIG_H__
#define CONFIG_H__

#define CWorker__timer 0

#define a_timer__emitter_id 0
#define b_timer__emitter_id 1
#define c_timer__emitter_id 2
#define d_timer__emitter_id 3

#define a_low__task_id 0
#define b_high__task_id 1
#define c_low__task_id 2
#define d_high__task_id 3

#define a_low__core 1
#define b_high__core 1
#define c_low__core 0
#define d_high__core 0

#define d_high__task_msg_queue_id 0
#define c_low__task_msg_queue_id 1
#define b_high__task_msg_queue_id 2
#define a_low__task_msg_queue_id 3
#define a_low__timer__sink_msg_queue_id 4
#define b_high__timer__sink_msg_queue_id 5
#define c_low__timer__sink_msg_queue_id 6
#define d_high__timer__sink_msg_queue_id 7

#define a_timer__timer_id 0
#define b_timer__timer_id 1
#define c_timer__timer_id 2
#define d_timer__timer_id 3

// Core of each periodic timer, indexed by timer id
#define TERMINA__APP_CONFIG__PERIODIC_TIMER_CORES { 1U, 1U, 0U, 0U }

#define TERMINA__APP_CONFIG__CORES 2

#define TERMINA__APP_CONFIG__POOLS 0

#define TERMINA__APP_CONFIG__TASKS 4

#define TERMINA__APP_CONFIG__PERIODIC_TIMERS 4

#define TERMINA__APP_CONFIG__MUTEXES 0

#define TERMINA__APP_CONFIG__IRQ_LOCKS 0

#define TERMINA__APP_CONFIG__MESSAGE_QUEUES 8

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
    )

#define TERMINA__TIME__MICROSECONDS_PER_TICK 10000U

#define TERMINA__INTERRUPT__NUMBER_OF_INTERRUPTS 93

#endif
