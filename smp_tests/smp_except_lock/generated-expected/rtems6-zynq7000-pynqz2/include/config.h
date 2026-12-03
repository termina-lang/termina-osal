#ifndef CONFIG_H__
#define CONFIG_H__

#define CFaulty__timer 0

#define CWaiter__go_in 0

#define faulty_timer__emitter_id 0
#define fpga_0_irq__emitter_id 1
#define system_except__emitter_id 2

#define slots__irq_lock_id 0

#define faulty_task__task_id 0
#define waiter_task__task_id 1

#define faulty_task__core 0
#define waiter_task__core 1

#define fault_handler__handler_id 0
#define toucher_handler__handler_id 1

#define waiter_task__task_msg_queue_id 0
#define faulty_task__task_msg_queue_id 1
#define faulty_task__timer__sink_msg_queue_id 2
#define go_channel__channel_msg_queue_id 3

#define faulty_timer__timer_id 0

// Core of each interrupt, indexed by vector, and of each periodic timer,
// indexed by timer id
#define TERMINA__APP_CONFIG__INTERRUPT_CORES { [61] = 0U }

#define TERMINA__APP_CONFIG__PERIODIC_TIMER_CORES { 0U }

#define TERMINA__APP_CONFIG__CORES 2

#define TERMINA__APP_CONFIG__POOLS 0

#define TERMINA__APP_CONFIG__TASKS 2

#define TERMINA__APP_CONFIG__PERIODIC_TIMERS 1

#define TERMINA__APP_CONFIG__MUTEXES 0

#define TERMINA__APP_CONFIG__IRQ_LOCKS 1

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
            sizeof(uint32_t) \
        ) \
    )

#define TERMINA__TIME__MICROSECONDS_PER_TICK 10000U

#define TERMINA__INTERRUPT__NUMBER_OF_INTERRUPTS 93

#endif
