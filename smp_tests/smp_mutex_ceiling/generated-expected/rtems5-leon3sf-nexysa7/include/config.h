#ifndef CONFIG_H__
#define CONFIG_H__

#define CBench__timer 0

#define CUser__timer 0

#define bench_0_timer__emitter_id 0
#define bench_1_timer__emitter_id 1
#define user_0_timer__emitter_id 2
#define user_1_timer__emitter_id 3

#define res_0__mutex_id 0
#define res_1__mutex_id 1

#define res_0__mutex_core 0
#define res_1__mutex_core 1

#define bench_0_task__task_id 0
#define bench_1_task__task_id 1
#define user_0_task__task_id 2
#define user_1_task__task_id 3

#define bench_0_task__core 0
#define bench_1_task__core 1
#define user_0_task__core 0
#define user_1_task__core 1

#define user_1_task__task_msg_queue_id 0
#define user_0_task__task_msg_queue_id 1
#define bench_1_task__task_msg_queue_id 2
#define bench_0_task__task_msg_queue_id 3
#define bench_0_task__timer__sink_msg_queue_id 4
#define bench_1_task__timer__sink_msg_queue_id 5
#define user_0_task__timer__sink_msg_queue_id 6
#define user_1_task__timer__sink_msg_queue_id 7

#define bench_0_timer__timer_id 0
#define bench_1_timer__timer_id 1
#define user_0_timer__timer_id 2
#define user_1_timer__timer_id 3

// Core of each periodic timer, indexed by timer id
#define TERMINA__APP_CONFIG__PERIODIC_TIMER_CORES { 0U, 1U, 0U, 1U }

#define TERMINA__APP_CONFIG__CORES 2

#define TERMINA__APP_CONFIG__POOLS 0

#define TERMINA__APP_CONFIG__TASKS 4

#define TERMINA__APP_CONFIG__PERIODIC_TIMERS 4

#define TERMINA__APP_CONFIG__MUTEXES 2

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

#define TERMINA__INTERRUPT__NUMBER_OF_INTERRUPTS 16

#endif
