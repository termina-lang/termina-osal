
#include <termina.h>

#include "app.h"

static void termina__app__init_tasks(termina__error_code_t * const status) {
    
    *status = termina__error__none;

    a_low._task_id = a_low__task_id;

    a_low._task_msg_queue_id = a_low__task_msg_queue_id;

    termina__task__init(a_low__task_id, 30, 4096U,
                        &termina__task_entry__CWorker, &a_low,
                        a_low__core, status);

    if (termina__error__none == *status) {
        
        b_high._task_id = b_high__task_id;

        b_high._task_msg_queue_id = b_high__task_msg_queue_id;

        termina__task__init(b_high__task_id, 15, 4096U,
                            &termina__task_entry__CWorker, &b_high,
                            b_high__core, status);

    }

    if (termina__error__none == *status) {
        
        c_low._task_id = c_low__task_id;

        c_low._task_msg_queue_id = c_low__task_msg_queue_id;

        termina__task__init(c_low__task_id, 40, 4096U,
                            &termina__task_entry__CWorker, &c_low,
                            c_low__core, status);

    }

    if (termina__error__none == *status) {
        
        d_high._task_id = d_high__task_id;

        d_high._task_msg_queue_id = d_high__task_msg_queue_id;

        termina__task__init(d_high__task_id, 20, 4096U,
                            &termina__task_entry__CWorker, &d_high,
                            d_high__core, status);

    }

}

static void termina__app__init_emitters(termina__error_code_t * const status) {
    
    termina__periodic_timer_connection_t timer_connection;

    *status = termina__error__none;

    timer_connection.type = termina__emitter_connection_type__task;
    timer_connection.task.task_msg_queue_id = a_low__task_msg_queue_id;
    timer_connection.task.sink_msgq_id = a_low__timer__sink_msg_queue_id;
    timer_connection.task.sink_port_id = CWorker__timer;

    a_low.timer = a_low__timer__sink_msg_queue_id;

    termina__periodic_timer__init(a_timer__timer_id, a_timer__emitter_id,
                                  &timer_connection, &a_timer.period, status);

    if (termina__error__none == *status) {
        
        timer_connection.type = termina__emitter_connection_type__task;
        timer_connection.task.task_msg_queue_id = b_high__task_msg_queue_id;
        timer_connection.task.sink_msgq_id = b_high__timer__sink_msg_queue_id;
        timer_connection.task.sink_port_id = CWorker__timer;

        b_high.timer = b_high__timer__sink_msg_queue_id;

        termina__periodic_timer__init(b_timer__timer_id, b_timer__emitter_id,
                                      &timer_connection, &b_timer.period,
                                      status);

    }

    if (termina__error__none == *status) {
        
        timer_connection.type = termina__emitter_connection_type__task;
        timer_connection.task.task_msg_queue_id = c_low__task_msg_queue_id;
        timer_connection.task.sink_msgq_id = c_low__timer__sink_msg_queue_id;
        timer_connection.task.sink_port_id = CWorker__timer;

        c_low.timer = c_low__timer__sink_msg_queue_id;

        termina__periodic_timer__init(c_timer__timer_id, c_timer__emitter_id,
                                      &timer_connection, &c_timer.period,
                                      status);

    }

    if (termina__error__none == *status) {
        
        timer_connection.type = termina__emitter_connection_type__task;
        timer_connection.task.task_msg_queue_id = d_high__task_msg_queue_id;
        timer_connection.task.sink_msgq_id = d_high__timer__sink_msg_queue_id;
        timer_connection.task.sink_port_id = CWorker__timer;

        d_high.timer = d_high__timer__sink_msg_queue_id;

        termina__periodic_timer__init(d_timer__timer_id, d_timer__emitter_id,
                                      &timer_connection, &d_timer.period,
                                      status);

    }

}

static void termina__app__init_msg_queues(termina__error_code_t * const status) {
    
    *status = termina__error__none;

    termina__msg_queue__init(d_high__task_msg_queue_id,
                             sizeof(termina__event_t), 1U, status);

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(c_low__task_msg_queue_id,
                                 sizeof(termina__event_t), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(b_high__task_msg_queue_id,
                                 sizeof(termina__event_t), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(a_low__task_msg_queue_id,
                                 sizeof(termina__event_t), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(a_low__timer__sink_msg_queue_id,
                                 sizeof(TimeVal), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(b_high__timer__sink_msg_queue_id,
                                 sizeof(TimeVal), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(c_low__timer__sink_msg_queue_id,
                                 sizeof(TimeVal), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(d_high__timer__sink_msg_queue_id,
                                 sizeof(TimeVal), 1U, status);

    }

}

void termina__app__init(termina__error_code_t * const status) {
    
    *status = termina__error__none;

    termina__app__init_globals();

    termina__app__init_msg_queues(status);

    if (termina__error__none == *status) {
        
        termina__app__init_emitters(status);

    }

    if (termina__error__none == *status) {
        
        termina__app__init_tasks(status);

    }

}
