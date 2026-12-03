
#include <termina.h>

#include "app.h"

static void termina__app__init_tasks(termina__error_code_t * const status) {
    
    *status = termina__error__none;

    bench_0_task._task_id = bench_0_task__task_id;

    bench_0_task._task_msg_queue_id = bench_0_task__task_msg_queue_id;

    termina__task__init(bench_0_task__task_id, 20, 4096U,
                        &termina__task_entry__CBench, &bench_0_task, bench_0_task__core, status);

    if (termina__error__none == *status) {
        
        bench_1_task._task_id = bench_1_task__task_id;

        bench_1_task._task_msg_queue_id = bench_1_task__task_msg_queue_id;

        termina__task__init(bench_1_task__task_id, 21, 4096U,
                            &termina__task_entry__CBench, &bench_1_task,
                            bench_1_task__core, status);

    }

    if (termina__error__none == *status) {
        
        user_0_task._task_id = user_0_task__task_id;

        user_0_task._task_msg_queue_id = user_0_task__task_msg_queue_id;

        termina__task__init(user_0_task__task_id, 10, 4096U,
                            &termina__task_entry__CUser, &user_0_task, user_0_task__core, status);

    }

    if (termina__error__none == *status) {
        
        user_1_task._task_id = user_1_task__task_id;

        user_1_task._task_msg_queue_id = user_1_task__task_msg_queue_id;

        termina__task__init(user_1_task__task_id, 11, 4096U,
                            &termina__task_entry__CUser, &user_1_task, user_1_task__core, status);

    }

}

static void termina__app__init_emitters(termina__error_code_t * const status) {
    
    termina__periodic_timer_connection_t timer_connection;

    *status = termina__error__none;

    timer_connection.type = termina__emitter_connection_type__task;
    timer_connection.task.task_msg_queue_id = bench_0_task__task_msg_queue_id;
    timer_connection.task.sink_msgq_id = bench_0_task__timer__sink_msg_queue_id;
    timer_connection.task.sink_port_id = CBench__timer;

    bench_0_task.timer = bench_0_task__timer__sink_msg_queue_id;

    termina__periodic_timer__init(bench_0_timer__timer_id,
                                  bench_0_timer__emitter_id, &timer_connection,
                                  &bench_0_timer.period, status);

    if (termina__error__none == *status) {
        
        timer_connection.type = termina__emitter_connection_type__task;
        timer_connection.task.task_msg_queue_id = bench_1_task__task_msg_queue_id;
        timer_connection.task.sink_msgq_id = bench_1_task__timer__sink_msg_queue_id;
        timer_connection.task.sink_port_id = CBench__timer;

        bench_1_task.timer = bench_1_task__timer__sink_msg_queue_id;

        termina__periodic_timer__init(bench_1_timer__timer_id,
                                      bench_1_timer__emitter_id,
                                      &timer_connection, &bench_1_timer.period,
                                      status);

    }

    if (termina__error__none == *status) {
        
        timer_connection.type = termina__emitter_connection_type__task;
        timer_connection.task.task_msg_queue_id = user_0_task__task_msg_queue_id;
        timer_connection.task.sink_msgq_id = user_0_task__timer__sink_msg_queue_id;
        timer_connection.task.sink_port_id = CUser__timer;

        user_0_task.timer = user_0_task__timer__sink_msg_queue_id;

        termina__periodic_timer__init(user_0_timer__timer_id,
                                      user_0_timer__emitter_id,
                                      &timer_connection, &user_0_timer.period,
                                      status);

    }

    if (termina__error__none == *status) {
        
        timer_connection.type = termina__emitter_connection_type__task;
        timer_connection.task.task_msg_queue_id = user_1_task__task_msg_queue_id;
        timer_connection.task.sink_msgq_id = user_1_task__timer__sink_msg_queue_id;
        timer_connection.task.sink_port_id = CUser__timer;

        user_1_task.timer = user_1_task__timer__sink_msg_queue_id;

        termina__periodic_timer__init(user_1_timer__timer_id,
                                      user_1_timer__emitter_id,
                                      &timer_connection, &user_1_timer.period,
                                      status);

    }

}

static void termina__app__init_mutexes(termina__error_code_t * const status) {
    
    MutexProtocol protocol;

    *status = termina__error__none;

    protocol._variant = MutexProtocol__Ceiling;
    protocol.Ceiling._0 = 10;

    termina__mutex__init(res_0__mutex_id, protocol, res_0__mutex_core,
                         status);

    if (termina__error__none == *status) {
        
        protocol._variant = MutexProtocol__Ceiling;
        protocol.Ceiling._0 = 11;

        termina__mutex__init(res_1__mutex_id, protocol, res_1__mutex_core,
                             status);

    }

}

static void termina__app__init_msg_queues(termina__error_code_t * const status) {
    
    *status = termina__error__none;

    termina__msg_queue__init(user_1_task__task_msg_queue_id,
                             sizeof(termina__event_t), 1U, status);

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(user_0_task__task_msg_queue_id,
                                 sizeof(termina__event_t), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(bench_1_task__task_msg_queue_id,
                                 sizeof(termina__event_t), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(bench_0_task__task_msg_queue_id,
                                 sizeof(termina__event_t), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(bench_0_task__timer__sink_msg_queue_id,
                                 sizeof(TimeVal), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(bench_1_task__timer__sink_msg_queue_id,
                                 sizeof(TimeVal), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(user_0_task__timer__sink_msg_queue_id,
                                 sizeof(TimeVal), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(user_1_task__timer__sink_msg_queue_id,
                                 sizeof(TimeVal), 1U, status);

    }

}

static void termina__app__enable_protection(void) {
    
    res_0._lock_type.type = termina__resource_lock_type__mutex;
    res_0._lock_type.mutex.mutex_id = res_0__mutex_id;

    res_1._lock_type.type = termina__resource_lock_type__mutex;
    res_1._lock_type.mutex.mutex_id = res_1__mutex_id;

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
