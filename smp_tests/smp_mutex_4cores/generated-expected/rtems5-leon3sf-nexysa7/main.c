
#include <termina.h>

#include "app.h"

static void termina__app__init_tasks(termina__error_code_t * const status) {
    
    *status = termina__error__none;

    local_a_task._task_id = local_a_task__task_id;

    local_a_task._task_msg_queue_id = local_a_task__task_msg_queue_id;

    termina__task__init(local_a_task__task_id, 40, 4096U,
                        &termina__task_entry__CAdder, &local_a_task,
                        local_a_task__core, status);

    if (termina__error__none == *status) {
        
        local_b_task._task_id = local_b_task__task_id;

        local_b_task._task_msg_queue_id = local_b_task__task_msg_queue_id;

        termina__task__init(local_b_task__task_id, 50, 4096U,
                            &termina__task_entry__CAdder, &local_b_task,
                            local_b_task__core, status);

    }

    if (termina__error__none == *status) {
        
        local_checker_task._task_id = local_checker_task__task_id;

        local_checker_task._task_msg_queue_id = local_checker_task__task_msg_queue_id;

        termina__task__init(local_checker_task__task_id, 60, 4096U,
                            &termina__task_entry__CChecker, &local_checker_task,
                            local_checker_task__core, status);

    }

    if (termina__error__none == *status) {
        
        shared_a_task._task_id = shared_a_task__task_id;

        shared_a_task._task_msg_queue_id = shared_a_task__task_msg_queue_id;

        termina__task__init(shared_a_task__task_id, 10, 4096U,
                            &termina__task_entry__CAdder, &shared_a_task,
                            shared_a_task__core, status);

    }

    if (termina__error__none == *status) {
        
        shared_b_task._task_id = shared_b_task__task_id;

        shared_b_task._task_msg_queue_id = shared_b_task__task_msg_queue_id;

        termina__task__init(shared_b_task__task_id, 20, 4096U,
                            &termina__task_entry__CAdder, &shared_b_task,
                            shared_b_task__core, status);

    }

    if (termina__error__none == *status) {
        
        shared_c_task._task_id = shared_c_task__task_id;

        shared_c_task._task_msg_queue_id = shared_c_task__task_msg_queue_id;

        termina__task__init(shared_c_task__task_id, 30, 4096U,
                            &termina__task_entry__CAdder, &shared_c_task,
                            shared_c_task__core, status);

    }

    if (termina__error__none == *status) {
        
        shared_checker_task._task_id = shared_checker_task__task_id;

        shared_checker_task._task_msg_queue_id = shared_checker_task__task_msg_queue_id;

        termina__task__init(shared_checker_task__task_id, 70, 4096U,
                            &termina__task_entry__CChecker,
                            &shared_checker_task,
                            shared_checker_task__core, status);

    }

}

static void termina__app__init_emitters(termina__error_code_t * const status) {
    
    termina__periodic_timer_connection_t timer_connection;

    *status = termina__error__none;

    timer_connection.type = termina__emitter_connection_type__task;
    timer_connection.task.task_msg_queue_id = local_a_task__task_msg_queue_id;
    timer_connection.task.sink_msgq_id = local_a_task__timer__sink_msg_queue_id;
    timer_connection.task.sink_port_id = CAdder__timer;

    local_a_task.timer = local_a_task__timer__sink_msg_queue_id;

    termina__periodic_timer__init(local_a_timer__timer_id,
                                  local_a_timer__emitter_id, &timer_connection,
                                  &local_a_timer.period, status);

    if (termina__error__none == *status) {
        
        timer_connection.type = termina__emitter_connection_type__task;
        timer_connection.task.task_msg_queue_id = local_b_task__task_msg_queue_id;
        timer_connection.task.sink_msgq_id = local_b_task__timer__sink_msg_queue_id;
        timer_connection.task.sink_port_id = CAdder__timer;

        local_b_task.timer = local_b_task__timer__sink_msg_queue_id;

        termina__periodic_timer__init(local_b_timer__timer_id,
                                      local_b_timer__emitter_id,
                                      &timer_connection, &local_b_timer.period,
                                      status);

    }

    if (termina__error__none == *status) {
        
        timer_connection.type = termina__emitter_connection_type__task;
        timer_connection.task.task_msg_queue_id = local_checker_task__task_msg_queue_id;
        timer_connection.task.sink_msgq_id = local_checker_task__timer__sink_msg_queue_id;
        timer_connection.task.sink_port_id = CChecker__timer;

        local_checker_task.timer = local_checker_task__timer__sink_msg_queue_id;

        termina__periodic_timer__init(local_checker_timer__timer_id,
                                      local_checker_timer__emitter_id,
                                      &timer_connection,
                                      &local_checker_timer.period, status);

    }

    if (termina__error__none == *status) {
        
        timer_connection.type = termina__emitter_connection_type__task;
        timer_connection.task.task_msg_queue_id = shared_a_task__task_msg_queue_id;
        timer_connection.task.sink_msgq_id = shared_a_task__timer__sink_msg_queue_id;
        timer_connection.task.sink_port_id = CAdder__timer;

        shared_a_task.timer = shared_a_task__timer__sink_msg_queue_id;

        termina__periodic_timer__init(shared_a_timer__timer_id,
                                      shared_a_timer__emitter_id,
                                      &timer_connection, &shared_a_timer.period,
                                      status);

    }

    if (termina__error__none == *status) {
        
        timer_connection.type = termina__emitter_connection_type__task;
        timer_connection.task.task_msg_queue_id = shared_b_task__task_msg_queue_id;
        timer_connection.task.sink_msgq_id = shared_b_task__timer__sink_msg_queue_id;
        timer_connection.task.sink_port_id = CAdder__timer;

        shared_b_task.timer = shared_b_task__timer__sink_msg_queue_id;

        termina__periodic_timer__init(shared_b_timer__timer_id,
                                      shared_b_timer__emitter_id,
                                      &timer_connection, &shared_b_timer.period,
                                      status);

    }

    if (termina__error__none == *status) {
        
        timer_connection.type = termina__emitter_connection_type__task;
        timer_connection.task.task_msg_queue_id = shared_c_task__task_msg_queue_id;
        timer_connection.task.sink_msgq_id = shared_c_task__timer__sink_msg_queue_id;
        timer_connection.task.sink_port_id = CAdder__timer;

        shared_c_task.timer = shared_c_task__timer__sink_msg_queue_id;

        termina__periodic_timer__init(shared_c_timer__timer_id,
                                      shared_c_timer__emitter_id,
                                      &timer_connection, &shared_c_timer.period,
                                      status);

    }

    if (termina__error__none == *status) {
        
        timer_connection.type = termina__emitter_connection_type__task;
        timer_connection.task.task_msg_queue_id = shared_checker_task__task_msg_queue_id;
        timer_connection.task.sink_msgq_id = shared_checker_task__timer__sink_msg_queue_id;
        timer_connection.task.sink_port_id = CChecker__timer;

        shared_checker_task.timer = shared_checker_task__timer__sink_msg_queue_id;

        termina__periodic_timer__init(shared_checker_timer__timer_id,
                                      shared_checker_timer__emitter_id,
                                      &timer_connection,
                                      &shared_checker_timer.period, status);

    }

}

static void termina__app__init_mutexes(termina__error_code_t * const status) {
    
    MutexProtocol protocol;

    *status = termina__error__none;

    protocol._variant = MutexProtocol__Ceiling;
    protocol.Ceiling._0 = 40;

    termina__mutex__init(local_res__mutex_id, protocol, local_res__mutex_core, status);

    if (termina__error__none == *status) {
        
        protocol._variant = MutexProtocol__MrsP;
        protocol.MrsP._0[0] = 10;
        protocol.MrsP._0[1] = 20;
        protocol.MrsP._0[2] = 30;
        protocol.MrsP._0[3] = 70;

        termina__mutex__init(shared_res__mutex_id, protocol, shared_res__mutex_core, status);

    }

}

static void termina__app__init_msg_queues(termina__error_code_t * const status) {
    
    *status = termina__error__none;

    termina__msg_queue__init(shared_checker_task__task_msg_queue_id,
                             sizeof(termina__event_t), 1U, status);

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(shared_c_task__task_msg_queue_id,
                                 sizeof(termina__event_t), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(shared_b_task__task_msg_queue_id,
                                 sizeof(termina__event_t), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(shared_a_task__task_msg_queue_id,
                                 sizeof(termina__event_t), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(local_checker_task__task_msg_queue_id,
                                 sizeof(termina__event_t), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(local_b_task__task_msg_queue_id,
                                 sizeof(termina__event_t), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(local_a_task__task_msg_queue_id,
                                 sizeof(termina__event_t), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(local_a_task__timer__sink_msg_queue_id,
                                 sizeof(TimeVal), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(local_b_task__timer__sink_msg_queue_id,
                                 sizeof(TimeVal), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(local_checker_task__timer__sink_msg_queue_id,
                                 sizeof(TimeVal), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(shared_a_task__timer__sink_msg_queue_id,
                                 sizeof(TimeVal), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(shared_b_task__timer__sink_msg_queue_id,
                                 sizeof(TimeVal), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(shared_c_task__timer__sink_msg_queue_id,
                                 sizeof(TimeVal), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(shared_checker_task__timer__sink_msg_queue_id,
                                 sizeof(TimeVal), 1U, status);

    }

}

static void termina__app__enable_protection(void) {
    
    local_res._lock_type.type = termina__resource_lock_type__mutex;
    local_res._lock_type.mutex.mutex_id = local_res__mutex_id;

    shared_res._lock_type.type = termina__resource_lock_type__mutex;
    shared_res._lock_type.mutex.mutex_id = shared_res__mutex_id;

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
        
        termina__app__init_tasks(status);

    }

}
