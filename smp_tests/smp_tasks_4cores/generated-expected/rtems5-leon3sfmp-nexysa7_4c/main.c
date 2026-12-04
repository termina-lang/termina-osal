
#include <termina.h>

#include "app.h"

static void termina__app__init_tasks(termina__error_code_t * const status) {
    
    *status = termina__error__none;

    a_idle_3._task_id = a_idle_3__task_id;

    a_idle_3._task_msg_queue_id = a_idle_3__task_msg_queue_id;

    termina__task__init(a_idle_3__task_id, 60, 4096U,
                        &termina__task_entry__CIdle, &a_idle_3,
                        a_idle_3__core, status);

    if (termina__error__none == *status) {
        
        b_idle_1._task_id = b_idle_1__task_id;

        b_idle_1._task_msg_queue_id = b_idle_1__task_msg_queue_id;

        termina__task__init(b_idle_1__task_id, 70, 4096U,
                            &termina__task_entry__CIdle, &b_idle_1,
                            b_idle_1__core, status);

    }

    if (termina__error__none == *status) {
        
        ring_0._task_id = ring_0__task_id;

        ring_0._task_msg_queue_id = ring_0__task_msg_queue_id;

        termina__task__init(ring_0__task_id, 10, 4096U,
                            &termina__task_entry__CRingFirst, &ring_0,
                            ring_0__core, status);

    }

    if (termina__error__none == *status) {
        
        ring_1._task_id = ring_1__task_id;

        ring_1._task_msg_queue_id = ring_1__task_msg_queue_id;

        termina__task__init(ring_1__task_id, 20, 4096U,
                            &termina__task_entry__CRingMiddle, &ring_1,
                            ring_1__core, status);

    }

    if (termina__error__none == *status) {
        
        ring_2._task_id = ring_2__task_id;

        ring_2._task_msg_queue_id = ring_2__task_msg_queue_id;

        termina__task__init(ring_2__task_id, 30, 4096U,
                            &termina__task_entry__CRingMiddle, &ring_2,
                            ring_2__core, status);

    }

    if (termina__error__none == *status) {
        
        ring_3._task_id = ring_3__task_id;

        ring_3._task_msg_queue_id = ring_3__task_msg_queue_id;

        termina__task__init(ring_3__task_id, 40, 4096U,
                            &termina__task_entry__CRingLast, &ring_3,
                            ring_3__core, status);

    }

}

static void termina__app__init_emitters(termina__error_code_t * const status) {
    
    termina__periodic_timer_connection_t timer_connection;

    *status = termina__error__none;

    timer_connection.type = termina__emitter_connection_type__task;
    timer_connection.task.task_msg_queue_id = b_idle_1__task_msg_queue_id;
    timer_connection.task.sink_msgq_id = b_idle_1__timer__sink_msg_queue_id;
    timer_connection.task.sink_port_id = CIdle__timer;

    b_idle_1.timer = b_idle_1__timer__sink_msg_queue_id;

    termina__periodic_timer__init(idle_1_timer__timer_id,
                                  idle_1_timer__emitter_id, &timer_connection,
                                  &idle_1_timer.period, status);

    if (termina__error__none == *status) {
        
        timer_connection.type = termina__emitter_connection_type__task;
        timer_connection.task.task_msg_queue_id = a_idle_3__task_msg_queue_id;
        timer_connection.task.sink_msgq_id = a_idle_3__timer__sink_msg_queue_id;
        timer_connection.task.sink_port_id = CIdle__timer;

        a_idle_3.timer = a_idle_3__timer__sink_msg_queue_id;

        termina__periodic_timer__init(idle_3_timer__timer_id,
                                      idle_3_timer__emitter_id,
                                      &timer_connection, &idle_3_timer.period,
                                      status);

    }

    if (termina__error__none == *status) {
        
        timer_connection.type = termina__emitter_connection_type__task;
        timer_connection.task.task_msg_queue_id = ring_0__task_msg_queue_id;
        timer_connection.task.sink_msgq_id = ring_0__timer__sink_msg_queue_id;
        timer_connection.task.sink_port_id = CRingFirst__timer;

        ring_0.timer = ring_0__timer__sink_msg_queue_id;

        termina__periodic_timer__init(ring_timer__timer_id,
                                      ring_timer__emitter_id, &timer_connection,
                                      &ring_timer.period, status);

    }

}

static void termina__app__init_msg_queues(termina__error_code_t * const status) {
    
    *status = termina__error__none;

    termina__msg_queue__init(ring_3__task_msg_queue_id,
                             sizeof(termina__event_t), 4U, status);

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(ring_2__task_msg_queue_id,
                                 sizeof(termina__event_t), 4U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(ring_1__task_msg_queue_id,
                                 sizeof(termina__event_t), 4U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(ring_0__task_msg_queue_id,
                                 sizeof(termina__event_t), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(b_idle_1__task_msg_queue_id,
                                 sizeof(termina__event_t), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(a_idle_3__task_msg_queue_id,
                                 sizeof(termina__event_t), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(a_idle_3__timer__sink_msg_queue_id,
                                 sizeof(TimeVal), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(b_idle_1__timer__sink_msg_queue_id,
                                 sizeof(TimeVal), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(ring_0__timer__sink_msg_queue_id,
                                 sizeof(TimeVal), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(ring_23__channel_msg_queue_id,
                                 sizeof(uint32_t), 4U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(ring_12__channel_msg_queue_id,
                                 sizeof(uint32_t), 4U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(ring_01__channel_msg_queue_id,
                                 sizeof(uint32_t), 4U, status);

    }

}

static void termina__app__init_channel_connections(void) {
    
    ring_01.task_id = ring_1__task_id;
    ring_01.task_msg_queue_id = ring_1__task_msg_queue_id;
    ring_01.channel_msg_queue_id = ring_01__channel_msg_queue_id;
    ring_01.port_id = CRingMiddle__value_in;

    ring_1.value_in = ring_01__channel_msg_queue_id;

    ring_12.task_id = ring_2__task_id;
    ring_12.task_msg_queue_id = ring_2__task_msg_queue_id;
    ring_12.channel_msg_queue_id = ring_12__channel_msg_queue_id;
    ring_12.port_id = CRingMiddle__value_in;

    ring_2.value_in = ring_12__channel_msg_queue_id;

    ring_23.task_id = ring_3__task_id;
    ring_23.task_msg_queue_id = ring_3__task_msg_queue_id;
    ring_23.channel_msg_queue_id = ring_23__channel_msg_queue_id;
    ring_23.port_id = CRingLast__value_in;

    ring_3.value_in = ring_23__channel_msg_queue_id;

}

void termina__app__init(termina__error_code_t * const status) {
    
    *status = termina__error__none;

    termina__app__init_globals();

    termina__app__init_msg_queues(status);

    if (termina__error__none == *status) {
        
        termina__app__init_channel_connections();

        termina__app__init_emitters(status);

    }

    if (termina__error__none == *status) {
        
        termina__app__init_tasks(status);

    }

}
