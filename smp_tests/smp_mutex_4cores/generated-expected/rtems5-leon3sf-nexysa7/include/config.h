#ifndef CONFIG_H__
#define CONFIG_H__

#define CAdder__timer 0

#define CChecker__timer 0

#define local_a_timer__emitter_id 0
#define local_b_timer__emitter_id 1
#define local_checker_timer__emitter_id 2
#define shared_a_timer__emitter_id 3
#define shared_b_timer__emitter_id 4
#define shared_c_timer__emitter_id 5
#define shared_checker_timer__emitter_id 6

#define local_res__mutex_id 0
#define shared_res__mutex_id 1

#define local_res__mutex_core 3
#define shared_res__mutex_core 0

#define local_a_task__task_id 0
#define local_b_task__task_id 1
#define local_checker_task__task_id 2
#define shared_a_task__task_id 3
#define shared_b_task__task_id 4
#define shared_c_task__task_id 5
#define shared_checker_task__task_id 6

#define local_a_task__core 3
#define local_b_task__core 3
#define local_checker_task__core 3
#define shared_a_task__core 0
#define shared_b_task__core 1
#define shared_c_task__core 2
#define shared_checker_task__core 3

#define shared_checker_task__task_msg_queue_id 0
#define shared_c_task__task_msg_queue_id 1
#define shared_b_task__task_msg_queue_id 2
#define shared_a_task__task_msg_queue_id 3
#define local_checker_task__task_msg_queue_id 4
#define local_b_task__task_msg_queue_id 5
#define local_a_task__task_msg_queue_id 6
#define local_a_task__timer__sink_msg_queue_id 7
#define local_b_task__timer__sink_msg_queue_id 8
#define local_checker_task__timer__sink_msg_queue_id 9
#define shared_a_task__timer__sink_msg_queue_id 10
#define shared_b_task__timer__sink_msg_queue_id 11
#define shared_c_task__timer__sink_msg_queue_id 12
#define shared_checker_task__timer__sink_msg_queue_id 13

#define local_a_timer__timer_id 0
#define local_b_timer__timer_id 1
#define local_checker_timer__timer_id 2
#define shared_a_timer__timer_id 3
#define shared_b_timer__timer_id 4
#define shared_c_timer__timer_id 5
#define shared_checker_timer__timer_id 6

// Core of each periodic timer, indexed by timer id
#define TERMINA__APP_CONFIG__PERIODIC_TIMER_CORES { 3U, 3U, 3U, 0U, 1U, 2U, 3U }

#define TERMINA__APP_CONFIG__CORES 4

#define TERMINA__APP_CONFIG__POOLS 0

#define TERMINA__APP_CONFIG__TASKS 7

#define TERMINA__APP_CONFIG__PERIODIC_TIMERS 7

#define TERMINA__APP_CONFIG__MUTEXES 2

#define TERMINA__APP_CONFIG__IRQ_LOCKS 0

#define TERMINA__APP_CONFIG__MESSAGE_QUEUES 14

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
