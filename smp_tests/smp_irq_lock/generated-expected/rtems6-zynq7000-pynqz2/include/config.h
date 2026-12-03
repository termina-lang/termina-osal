#ifndef CONFIG_H__
#define CONFIG_H__

#define CAdderA__timer 0

#define CAdderB__timer 0

#define CChecker__timer 0

#define adder_a_timer__emitter_id 0
#define adder_b_timer__emitter_id 1
#define checker_timer__emitter_id 2
#define fpga_0_irq__emitter_id 3

#define system_entry__mutex_id 0

#define system_entry__mutex_core 0

#define shared_counter__irq_lock_id 0

#define adder_a_task__task_id 0
#define adder_b_task__task_id 1
#define checker_task__task_id 2

#define adder_a_task__core 0
#define adder_b_task__core 0
#define checker_task__core 0

#define irq_handler__handler_id 0

#define checker_task__task_msg_queue_id 0
#define adder_b_task__task_msg_queue_id 1
#define adder_a_task__task_msg_queue_id 2
#define adder_a_task__timer__sink_msg_queue_id 3
#define adder_b_task__timer__sink_msg_queue_id 4
#define checker_task__timer__sink_msg_queue_id 5

#define adder_a_timer__timer_id 0
#define adder_b_timer__timer_id 1
#define checker_timer__timer_id 2

// Core of each interrupt, indexed by vector, and of each periodic timer,
// indexed by timer id
#define TERMINA__APP_CONFIG__INTERRUPT_CORES { [61] = 0U }

#define TERMINA__APP_CONFIG__PERIODIC_TIMER_CORES { 0U, 0U, 0U }

#define TERMINA__APP_CONFIG__CORES 1

#define TERMINA__APP_CONFIG__POOLS 0

#define TERMINA__APP_CONFIG__TASKS 3

#define TERMINA__APP_CONFIG__PERIODIC_TIMERS 3

#define TERMINA__APP_CONFIG__MUTEXES 1

#define TERMINA__APP_CONFIG__IRQ_LOCKS 1

#define TERMINA__APP_CONFIG__MESSAGE_QUEUES 6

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
