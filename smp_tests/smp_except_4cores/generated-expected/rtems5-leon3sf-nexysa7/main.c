
#include <termina.h>

#include "app.h"

static void termina__app__init_tasks(termina__error_code_t * const status) {
    
    *status = termina__error__none;

    faulty_task._task_id = faulty_task__task_id;

    faulty_task._task_msg_queue_id = faulty_task__task_msg_queue_id;

    termina__task__init(faulty_task__task_id, 10, 4096U,
                        &termina__task_entry__CFaulty, &faulty_task,
                        faulty_task__core, status);

    if (termina__error__none == *status) {
        
        heartbeat_0._task_id = heartbeat_0__task_id;

        heartbeat_0._task_msg_queue_id = heartbeat_0__task_msg_queue_id;

        termina__task__init(heartbeat_0__task_id, 20, 4096U,
                            &termina__task_entry__CHeartbeat, &heartbeat_0,
                            heartbeat_0__core, status);

    }

    if (termina__error__none == *status) {
        
        heartbeat_1._task_id = heartbeat_1__task_id;

        heartbeat_1._task_msg_queue_id = heartbeat_1__task_msg_queue_id;

        termina__task__init(heartbeat_1__task_id, 21, 4096U,
                            &termina__task_entry__CHeartbeat, &heartbeat_1,
                            heartbeat_1__core, status);

    }

    if (termina__error__none == *status) {
        
        heartbeat_3._task_id = heartbeat_3__task_id;

        heartbeat_3._task_msg_queue_id = heartbeat_3__task_msg_queue_id;

        termina__task__init(heartbeat_3__task_id, 22, 4096U,
                            &termina__task_entry__CHeartbeat, &heartbeat_3,
                            heartbeat_3__core, status);

    }

}

static void termina__app__init_handlers(void) {
    
    fault_handler._handler_id = fault_handler__handler_id;

}

static void termina__app__init_emitters(termina__error_code_t * const status) {
    
    termina__periodic_timer_connection_t timer_connection;

    termina__system_except_connection_t except_connection;

    *status = termina__error__none;

    timer_connection.type = termina__emitter_connection_type__task;
    timer_connection.task.task_msg_queue_id = faulty_task__task_msg_queue_id;
    timer_connection.task.sink_msgq_id = faulty_task__timer__sink_msg_queue_id;
    timer_connection.task.sink_port_id = CFaulty__timer;

    faulty_task.timer = faulty_task__timer__sink_msg_queue_id;

    termina__periodic_timer__init(faulty_timer__timer_id,
                                  faulty_timer__emitter_id, &timer_connection,
                                  &faulty_timer.period, status);

    if (termina__error__none == *status) {
        
        except_connection.handler_object = (void *)&fault_handler;
        except_connection.handler_id = fault_handler__handler_id;
        except_connection.handler_action = &CFault__on_fault;

        termina__except__init_emitter(system_except__emitter_id,
                                      &except_connection);

    }

}

static void termina__app__init_msg_queues(termina__error_code_t * const status) {
    
    *status = termina__error__none;

    termina__msg_queue__init(heartbeat_3__task_msg_queue_id,
                             sizeof(termina__event_t), 1U, status);

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(heartbeat_1__task_msg_queue_id,
                                 sizeof(termina__event_t), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(heartbeat_0__task_msg_queue_id,
                                 sizeof(termina__event_t), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(faulty_task__task_msg_queue_id,
                                 sizeof(termina__event_t), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(faulty_task__timer__sink_msg_queue_id,
                                 sizeof(TimeVal), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(go_3__channel_msg_queue_id, sizeof(uint32_t),
                                 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(go_1__channel_msg_queue_id, sizeof(uint32_t),
                                 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(go_0__channel_msg_queue_id, sizeof(uint32_t),
                                 1U, status);

    }

}

static void termina__app__init_channel_connections(void) {
    
    go_0.task_id = heartbeat_0__task_id;
    go_0.task_msg_queue_id = heartbeat_0__task_msg_queue_id;
    go_0.channel_msg_queue_id = go_0__channel_msg_queue_id;
    go_0.port_id = CHeartbeat__go_in;

    heartbeat_0.go_in = go_0__channel_msg_queue_id;

    go_1.task_id = heartbeat_1__task_id;
    go_1.task_msg_queue_id = heartbeat_1__task_msg_queue_id;
    go_1.channel_msg_queue_id = go_1__channel_msg_queue_id;
    go_1.port_id = CHeartbeat__go_in;

    heartbeat_1.go_in = go_1__channel_msg_queue_id;

    go_3.task_id = heartbeat_3__task_id;
    go_3.task_msg_queue_id = heartbeat_3__task_msg_queue_id;
    go_3.channel_msg_queue_id = go_3__channel_msg_queue_id;
    go_3.port_id = CHeartbeat__go_in;

    heartbeat_3.go_in = go_3__channel_msg_queue_id;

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
        
        termina__app__init_handlers();

        termina__app__init_tasks(status);

    }

}
