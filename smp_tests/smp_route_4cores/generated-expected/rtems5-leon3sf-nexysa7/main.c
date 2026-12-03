
#include <termina.h>

#include "app.h"

static void termina__app__init_tasks(termina__error_code_t * const status) {
    
    *status = termina__error__none;

    checker_task._task_id = checker_task__task_id;

    checker_task._task_msg_queue_id = checker_task__task_msg_queue_id;

    termina__task__init(checker_task__task_id, 20, 4096U,
                        &termina__task_entry__CChecker, &checker_task, checker_task__core, status);

    if (termina__error__none == *status) {
        
        raiser_task._task_id = raiser_task__task_id;

        raiser_task._task_msg_queue_id = raiser_task__task_msg_queue_id;

        termina__task__init(raiser_task__task_id, 10, 4096U,
                            &termina__task_entry__CRaiser, &raiser_task,
                            raiser_task__core, status);

    }

}

static void termina__app__init_handlers(void) {
    
    irq_10_handler._handler_id = irq_10_handler__handler_id;

    irq_11_handler._handler_id = irq_11_handler__handler_id;

    irq_12_handler._handler_id = irq_12_handler__handler_id;

    irq_13_handler._handler_id = irq_13_handler__handler_id;

    tick_core_0_handler._handler_id = tick_core_0_handler__handler_id;

    tick_core_1_handler._handler_id = tick_core_1_handler__handler_id;

    tick_core_2_handler._handler_id = tick_core_2_handler__handler_id;

    tick_core_3_handler._handler_id = tick_core_3_handler__handler_id;

}

static void termina__app__init_emitters(termina__error_code_t * const status) {
    
    termina__periodic_timer_connection_t timer_connection;

    termina__interrupt_connection_t interrupt_connection;

    *status = termina__error__none;

    timer_connection.type = termina__emitter_connection_type__task;
    timer_connection.task.task_msg_queue_id = checker_task__task_msg_queue_id;
    timer_connection.task.sink_msgq_id = checker_task__timer__sink_msg_queue_id;
    timer_connection.task.sink_port_id = CChecker__timer;

    checker_task.timer = checker_task__timer__sink_msg_queue_id;

    termina__periodic_timer__init(checker_timer__timer_id,
                                  checker_timer__emitter_id, &timer_connection,
                                  &checker_timer.period, status);

    if (termina__error__none == *status) {
        
        interrupt_connection.type = termina__emitter_connection_type__handler;
        interrupt_connection.handler.handler_object = (void *)&irq_10_handler;
        interrupt_connection.handler.handler_id = irq_10_handler__handler_id;
        interrupt_connection.handler.handler_action = &CIrqCounter__on_irq;

        termina__interrupt__init(10, irq_10__emitter_id, &interrupt_connection,
                                 status);

    }

    if (termina__error__none == *status) {
        
        interrupt_connection.type = termina__emitter_connection_type__handler;
        interrupt_connection.handler.handler_object = (void *)&irq_11_handler;
        interrupt_connection.handler.handler_id = irq_11_handler__handler_id;
        interrupt_connection.handler.handler_action = &CIrqCounter__on_irq;

        termina__interrupt__init(11, irq_11__emitter_id, &interrupt_connection,
                                 status);

    }

    if (termina__error__none == *status) {
        
        interrupt_connection.type = termina__emitter_connection_type__handler;
        interrupt_connection.handler.handler_object = (void *)&irq_12_handler;
        interrupt_connection.handler.handler_id = irq_12_handler__handler_id;
        interrupt_connection.handler.handler_action = &CIrqCounter__on_irq;

        termina__interrupt__init(12, irq_12__emitter_id, &interrupt_connection,
                                 status);

    }

    if (termina__error__none == *status) {
        
        interrupt_connection.type = termina__emitter_connection_type__handler;
        interrupt_connection.handler.handler_object = (void *)&irq_13_handler;
        interrupt_connection.handler.handler_id = irq_13_handler__handler_id;
        interrupt_connection.handler.handler_action = &CIrqCounter__on_irq;

        termina__interrupt__init(13, irq_13__emitter_id, &interrupt_connection,
                                 status);

    }

    if (termina__error__none == *status) {
        
        timer_connection.type = termina__emitter_connection_type__task;
        timer_connection.task.task_msg_queue_id = raiser_task__task_msg_queue_id;
        timer_connection.task.sink_msgq_id = raiser_task__timer__sink_msg_queue_id;
        timer_connection.task.sink_port_id = CRaiser__timer;

        raiser_task.timer = raiser_task__timer__sink_msg_queue_id;

        termina__periodic_timer__init(raise_timer__timer_id,
                                      raise_timer__emitter_id,
                                      &timer_connection, &raise_timer.period,
                                      status);

    }

    if (termina__error__none == *status) {
        
        timer_connection.type = termina__emitter_connection_type__handler;
        timer_connection.handler.handler_object = (void *)&tick_core_0_handler;
        timer_connection.handler.handler_id = tick_core_0_handler__handler_id;
        timer_connection.handler.handler_action = &CTickChecker__on_tick;

        termina__periodic_timer__init(tick_core_0_timer__timer_id,
                                      tick_core_0_timer__emitter_id,
                                      &timer_connection,
                                      &tick_core_0_timer.period, status);

    }

    if (termina__error__none == *status) {
        
        timer_connection.type = termina__emitter_connection_type__handler;
        timer_connection.handler.handler_object = (void *)&tick_core_1_handler;
        timer_connection.handler.handler_id = tick_core_1_handler__handler_id;
        timer_connection.handler.handler_action = &CTickChecker__on_tick;

        termina__periodic_timer__init(tick_core_1_timer__timer_id,
                                      tick_core_1_timer__emitter_id,
                                      &timer_connection,
                                      &tick_core_1_timer.period, status);

    }

    if (termina__error__none == *status) {
        
        timer_connection.type = termina__emitter_connection_type__handler;
        timer_connection.handler.handler_object = (void *)&tick_core_2_handler;
        timer_connection.handler.handler_id = tick_core_2_handler__handler_id;
        timer_connection.handler.handler_action = &CTickChecker__on_tick;

        termina__periodic_timer__init(tick_core_2_timer__timer_id,
                                      tick_core_2_timer__emitter_id,
                                      &timer_connection,
                                      &tick_core_2_timer.period, status);

    }

    if (termina__error__none == *status) {
        
        timer_connection.type = termina__emitter_connection_type__handler;
        timer_connection.handler.handler_object = (void *)&tick_core_3_handler;
        timer_connection.handler.handler_id = tick_core_3_handler__handler_id;
        timer_connection.handler.handler_action = &CTickChecker__on_tick;

        termina__periodic_timer__init(tick_core_3_timer__timer_id,
                                      tick_core_3_timer__emitter_id,
                                      &timer_connection,
                                      &tick_core_3_timer.period, status);

    }

}

static void termina__app__init_msg_queues(termina__error_code_t * const status) {
    
    *status = termina__error__none;

    termina__msg_queue__init(raiser_task__task_msg_queue_id,
                             sizeof(termina__event_t), 1U, status);

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(checker_task__task_msg_queue_id,
                                 sizeof(termina__event_t), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(checker_task__timer__sink_msg_queue_id,
                                 sizeof(TimeVal), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(raiser_task__timer__sink_msg_queue_id,
                                 sizeof(TimeVal), 1U, status);

    }

}

static void termina__app__init_irq_locks(termina__error_code_t * const status) {
    
    *status = termina__error__none;

    termina__irq_lock__init(irq_10_counter__irq_lock_id, status);

    if (termina__error__none == *status) {
        
        termina__irq_lock__init(irq_11_counter__irq_lock_id, status);

    }

    if (termina__error__none == *status) {
        
        termina__irq_lock__init(irq_12_counter__irq_lock_id, status);

    }

    if (termina__error__none == *status) {
        
        termina__irq_lock__init(irq_13_counter__irq_lock_id, status);

    }

}

static void termina__app__enable_protection(void) {
    
    irq_10_counter._lock_type.type = termina__resource_lock_type__irq;
    irq_10_counter._lock_type.irq.lock_id = irq_10_counter__irq_lock_id;

    irq_11_counter._lock_type.type = termina__resource_lock_type__irq;
    irq_11_counter._lock_type.irq.lock_id = irq_11_counter__irq_lock_id;

    irq_12_counter._lock_type.type = termina__resource_lock_type__irq;
    irq_12_counter._lock_type.irq.lock_id = irq_12_counter__irq_lock_id;

    irq_13_counter._lock_type.type = termina__resource_lock_type__irq;
    irq_13_counter._lock_type.irq.lock_id = irq_13_counter__irq_lock_id;

}

void termina__app__init(termina__error_code_t * const status) {
    
    *status = termina__error__none;

    termina__app__init_globals();

    termina__app__init_msg_queues(status);

    if (termina__error__none == *status) {
        
        termina__app__init_irq_locks(status);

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
