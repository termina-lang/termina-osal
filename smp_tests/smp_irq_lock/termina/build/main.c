
#include <termina.h>

#include "app.h"

static void termina__app__init_tasks(termina__error_code_t * const status) {
    
    *status = termina__error__none;

    adder_a_task._task_id = adder_a_task__task_id;

    adder_a_task._task_msg_queue_id = adder_a_task__task_msg_queue_id;

    termina__task__init(adder_a_task__task_id, 10, 4096U,
                        &termina__task_entry__CAdderA, &adder_a_task, status);

    if (termina__error__none == *status) {
        
        adder_b_task._task_id = adder_b_task__task_id;

        adder_b_task._task_msg_queue_id = adder_b_task__task_msg_queue_id;

        termina__task__init(adder_b_task__task_id, 20, 4096U,
                            &termina__task_entry__CAdderB, &adder_b_task,
                            status);

    }

    if (termina__error__none == *status) {
        
        checker_task._task_id = checker_task__task_id;

        checker_task._task_msg_queue_id = checker_task__task_msg_queue_id;

        termina__task__init(checker_task__task_id, 30, 4096U,
                            &termina__task_entry__CChecker, &checker_task,
                            status);

    }

}

static void termina__app__init_handlers(void) {
    
    irq10_handler._handler_id = irq10_handler__handler_id;

}

static void termina__app__init_emitters(termina__error_code_t * const status) {
    
    termina__periodic_timer_connection_t timer_connection;

    termina__interrupt_connection_t interrupt_connection;

    *status = termina__error__none;

    timer_connection.type = termina__emitter_connection_type__task;
    timer_connection.task.task_msg_queue_id = adder_a_task__task_msg_queue_id;
    timer_connection.task.sink_msgq_id = adder_a_task__timer__sink_msg_queue_id;
    timer_connection.task.sink_port_id = CAdderA__timer;

    adder_a_task.timer = adder_a_task__timer__sink_msg_queue_id;

    termina__periodic_timer__init(adder_a_timer__timer_id,
                                  adder_a_timer__emitter_id, &timer_connection,
                                  &adder_a_timer.period, status);

    if (termina__error__none == *status) {
        
        timer_connection.type = termina__emitter_connection_type__task;
        timer_connection.task.task_msg_queue_id = adder_b_task__task_msg_queue_id;
        timer_connection.task.sink_msgq_id = adder_b_task__timer__sink_msg_queue_id;
        timer_connection.task.sink_port_id = CAdderB__timer;

        adder_b_task.timer = adder_b_task__timer__sink_msg_queue_id;

        termina__periodic_timer__init(adder_b_timer__timer_id,
                                      adder_b_timer__emitter_id,
                                      &timer_connection, &adder_b_timer.period,
                                      status);

    }

    if (termina__error__none == *status) {
        
        timer_connection.type = termina__emitter_connection_type__task;
        timer_connection.task.task_msg_queue_id = checker_task__task_msg_queue_id;
        timer_connection.task.sink_msgq_id = checker_task__timer__sink_msg_queue_id;
        timer_connection.task.sink_port_id = CChecker__timer;

        checker_task.timer = checker_task__timer__sink_msg_queue_id;

        termina__periodic_timer__init(checker_timer__timer_id,
                                      checker_timer__emitter_id,
                                      &timer_connection, &checker_timer.period,
                                      status);

    }

    if (termina__error__none == *status) {
        
        interrupt_connection.type = termina__emitter_connection_type__handler;
        interrupt_connection.handler.handler_object = (void *)&irq10_handler;
        interrupt_connection.handler.handler_id = irq10_handler__handler_id;
        interrupt_connection.handler.handler_action = &CIrqAdder__on_irq;

        termina__interrupt__init(10, irq_10__emitter_id, &interrupt_connection,
                                 status);

    }

}

static void termina__app__init_mutexes(termina__error_code_t * const status) {
    
    MutexProtocol protocol;

    *status = termina__error__none;

    protocol._variant = MutexProtocol__Ceiling;
    protocol.Ceiling._0 = 10;

    termina__mutex__init(system_entry__mutex_id, protocol, status);

}

static void termina__app__init_msg_queues(termina__error_code_t * const status) {
    
    *status = termina__error__none;

    termina__msg_queue__init(checker_task__task_msg_queue_id,
                             sizeof(termina__event_t), 1U, status);

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(adder_b_task__task_msg_queue_id,
                                 sizeof(termina__event_t), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(adder_a_task__task_msg_queue_id,
                                 sizeof(termina__event_t), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(adder_a_task__timer__sink_msg_queue_id,
                                 sizeof(TimeVal), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(adder_b_task__timer__sink_msg_queue_id,
                                 sizeof(TimeVal), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(checker_task__timer__sink_msg_queue_id,
                                 sizeof(TimeVal), 1U, status);

    }

}

static void termina__app__enable_protection(void) {
    
    shared_counter._lock_type.type = termina__resource_lock_type__irq;

    system_entry._lock_type.type = termina__resource_lock_type__mutex;
    system_entry._lock_type.mutex.mutex_id = system_entry__mutex_id;

}

void termina__app__init(termina__error_code_t * const status) {
    
    *status = termina__error__none;

    termina__app__init_globals();

    termina__app__init_msg_queues(status);

    if (termina__error__none == *status) {
        
        termina__app__init_mutexes(status);

    }

    if (termina__error__none == *status) {
        
        termina__app__enable_protection();

        termina__app__init_emitters(status);

    }

    if (termina__error__none == *status) {
        
        termina__app__init_handlers();

        termina__app__init_tasks(status);

    }

}
