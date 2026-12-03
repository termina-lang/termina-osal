#ifndef CONFIG_H__
#define CONFIG_H__

#define CFaulty__timer 0

#define CHeartbeat__go_in 0

#define faulty_timer__emitter_id 0
#define system_except__emitter_id 1

#define faulty_task__task_id 0
#define heartbeat_0__task_id 1
#define heartbeat_1__task_id 2
#define heartbeat_3__task_id 3

#define faulty_task__core 2
#define heartbeat_0__core 0
#define heartbeat_1__core 1
#define heartbeat_3__core 3

#define fault_handler__handler_id 0

#define heartbeat_3__task_msg_queue_id 0
#define heartbeat_1__task_msg_queue_id 1
#define heartbeat_0__task_msg_queue_id 2
#define faulty_task__task_msg_queue_id 3
#define faulty_task__timer__sink_msg_queue_id 4
#define go_3__channel_msg_queue_id 5
#define go_1__channel_msg_queue_id 6
#define go_0__channel_msg_queue_id 7

#define faulty_timer__timer_id 0

// Core of each periodic timer, indexed by timer id
#define TERMINA__APP_CONFIG__PERIODIC_TIMER_CORES { 2U }

#define TERMINA__APP_CONFIG__CORES 4

#define TERMINA__APP_CONFIG__POOLS 0

#define TERMINA__APP_CONFIG__TASKS 4

#define TERMINA__APP_CONFIG__PERIODIC_TIMERS 1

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
            sizeof(uint32_t) \
        ) \
    + \
        TERMINA__APP_CONFIG__MESSAGE_QUEUE_BUFFER( \
            1U, \
            sizeof(uint32_t) \
        ) \
    + \
        TERMINA__APP_CONFIG__MESSAGE_QUEUE_BUFFER( \
            1U, \
            sizeof(uint32_t) \
        ) \
    )

#define TERMINA__TIME__MICROSECONDS_PER_TICK 10000U

#define TERMINA__INTERRUPT__NUMBER_OF_INTERRUPTS 16

#endif
