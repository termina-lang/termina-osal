
#include <termina.h>

#include "app.h"

static max_align_t termina__pool_memory__tc_pool[termina__pool__area_length(sizeof(TCDescriptor),
                                                                            4U)];

static void termina__app__init_tasks(termina__error_code_t * const status) {
    
    *status = termina__error__none;

    downlink_task._task_id = downlink_task__task_id;

    downlink_task._task_msg_queue_id = downlink_task__task_msg_queue_id;

    termina__task__init(downlink_task__task_id, 30, 4096U,
                        &termina__task_entry__CDownlinkTask, &downlink_task,
                        downlink_task__core, status);

    if (termina__error__none == *status) {
        
        ground_task._task_id = ground_task__task_id;

        ground_task._task_msg_queue_id = ground_task__task_msg_queue_id;

        termina__task__init(ground_task__task_id, 40, 4096U,
                            &termina__task_entry__CGroundTask, &ground_task,
                            ground_task__core, status);

    }

    if (termina__error__none == *status) {
        
        hk_task._task_id = hk_task__task_id;

        hk_task._task_msg_queue_id = hk_task__task_msg_queue_id;

        termina__task__init(hk_task__task_id, 20, 4096U,
                            &termina__task_entry__CHKTask, &hk_task, hk_task__core, status);

    }

    if (termina__error__none == *status) {
        
        manager_task._task_id = manager_task__task_id;

        manager_task._task_msg_queue_id = manager_task__task_msg_queue_id;

        termina__task__init(manager_task__task_id, 10, 4096U,
                            &termina__task_entry__CManagerTask, &manager_task,
                            manager_task__core, status);

    }

    if (termina__error__none == *status) {
        
        verdict_task._task_id = verdict_task__task_id;

        verdict_task._task_msg_queue_id = verdict_task__task_msg_queue_id;

        termina__task__init(verdict_task__task_id, 50, 4096U,
                            &termina__task_entry__CVerdictTask, &verdict_task,
                            verdict_task__core, status);

    }

}

static void termina__app__init_handlers(void) {
    
    tc_receiver._handler_id = tc_receiver__handler_id;

}

static void termina__app__init_emitters(termina__error_code_t * const status) {
    
    termina__periodic_timer_connection_t timer_connection;

    termina__interrupt_connection_t interrupt_connection;

    *status = termina__error__none;

    timer_connection.type = termina__emitter_connection_type__task;
    timer_connection.task.task_msg_queue_id = downlink_task__task_msg_queue_id;
    timer_connection.task.sink_msgq_id = downlink_task__timer__sink_msg_queue_id;
    timer_connection.task.sink_port_id = CDownlinkTask__timer;

    downlink_task.timer = downlink_task__timer__sink_msg_queue_id;

    termina__periodic_timer__init(downlink_timer__timer_id,
                                  downlink_timer__emitter_id, &timer_connection,
                                  &downlink_timer.period, status);

    if (termina__error__none == *status) {
        
        timer_connection.type = termina__emitter_connection_type__task;
        timer_connection.task.task_msg_queue_id = verdict_task__task_msg_queue_id;
        timer_connection.task.sink_msgq_id = verdict_task__end_timer__sink_msg_queue_id;
        timer_connection.task.sink_port_id = CVerdictTask__end_timer;

        verdict_task.end_timer = verdict_task__end_timer__sink_msg_queue_id;

        termina__periodic_timer__init(end_timer__timer_id,
                                      end_timer__emitter_id, &timer_connection,
                                      &end_timer.period, status);

    }

    if (termina__error__none == *status) {
        
        timer_connection.type = termina__emitter_connection_type__task;
        timer_connection.task.task_msg_queue_id = ground_task__task_msg_queue_id;
        timer_connection.task.sink_msgq_id = ground_task__timer__sink_msg_queue_id;
        timer_connection.task.sink_port_id = CGroundTask__timer;

        ground_task.timer = ground_task__timer__sink_msg_queue_id;

        termina__periodic_timer__init(ground_timer__timer_id,
                                      ground_timer__emitter_id,
                                      &timer_connection, &ground_timer.period,
                                      status);

    }

    if (termina__error__none == *status) {
        
        timer_connection.type = termina__emitter_connection_type__task;
        timer_connection.task.task_msg_queue_id = hk_task__task_msg_queue_id;
        timer_connection.task.sink_msgq_id = hk_task__timer__sink_msg_queue_id;
        timer_connection.task.sink_port_id = CHKTask__timer;

        hk_task.timer = hk_task__timer__sink_msg_queue_id;

        termina__periodic_timer__init(hk_timer__timer_id, hk_timer__emitter_id,
                                      &timer_connection, &hk_timer.period,
                                      status);

    }

    if (termina__error__none == *status) {
        
        interrupt_connection.type = termina__emitter_connection_type__handler;
        interrupt_connection.handler.handler_object = (void *)&tc_receiver;
        interrupt_connection.handler.handler_id = tc_receiver__handler_id;
        interrupt_connection.handler.handler_action = &CTCReceiver__receive_tc;

        termina__interrupt__init(10, irq_10__emitter_id, &interrupt_connection,
                                 status);

    }

}

static void termina__app__init_mutexes(termina__error_code_t * const status) {
    
    MutexProtocol protocol;

    *status = termina__error__none;

    // Used from cores 2 (downlink_task 30) and 3 (verdict_task 50):
    // MrsP. Cores 0 and 1 never take it: any valid priority
    protocol._variant = MutexProtocol__MrsP;
    protocol.MrsP._0[0] = 10;
    protocol.MrsP._0[1] = 20;
    protocol.MrsP._0[2] = 30;
    protocol.MrsP._0[3] = 50;

    termina__mutex__init(ground_checker__mutex_id, protocol, ground_checker__mutex_core,
                         status);

    if (termina__error__none == *status) {
        
        // Used from cores 0 (manager_task 10) and 1 (hk_task 20): MrsP
        // Cores 2 and 3 never take it: any valid priority
        protocol._variant = MutexProtocol__MrsP;
        protocol.MrsP._0[0] = 10;
        protocol.MrsP._0[1] = 20;
        protocol.MrsP._0[2] = 30;
        protocol.MrsP._0[3] = 40;

        termina__mutex__init(hk_subsystem__mutex_id, protocol, hk_subsystem__mutex_core,
                             status);

    }

    if (termina__error__none == *status) {
        
        // core 0: manager_task 10; core 1: hk_task 20 (through hk_subsystem);
        // core 2: downlink_task 30; core 3: verdict_task 50: MrsP
        protocol._variant = MutexProtocol__MrsP;
        protocol.MrsP._0[0] = 10;
        protocol.MrsP._0[1] = 20;
        protocol.MrsP._0[2] = 30;
        protocol.MrsP._0[3] = 50;

        termina__mutex__init(tm_store__mutex_id, protocol, tm_store__mutex_core,
                             status);

    }

}

static void termina__app__init_irq_locks(termina__error_code_t * const status) {
    
    *status = termina__error__none;

    termina__irq_lock__init(tc_pool__irq_lock_id, status);

}

static void termina__app__init_pools(termina__error_code_t * const status) {
    
    *status = termina__error__none;

    tc_pool.pool_id = tc_pool__pool_id;

    termina__pool__init(&tc_pool, (void *)termina__pool_memory__tc_pool,
                        sizeof(termina__pool_memory__tc_pool),
                        sizeof(TCDescriptor), status);

}

static void termina__app__init_msg_queues(termina__error_code_t * const status) {
    
    *status = termina__error__none;

    termina__msg_queue__init(verdict_task__task_msg_queue_id,
                             sizeof(termina__event_t), 1U, status);

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(manager_task__task_msg_queue_id,
                                 sizeof(termina__event_t), 4U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(hk_task__task_msg_queue_id,
                                 sizeof(termina__event_t), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(ground_task__task_msg_queue_id,
                                 sizeof(termina__event_t), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(downlink_task__task_msg_queue_id,
                                 sizeof(termina__event_t), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(downlink_task__timer__sink_msg_queue_id,
                                 sizeof(TimeVal), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(ground_task__timer__sink_msg_queue_id,
                                 sizeof(TimeVal), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(hk_task__timer__sink_msg_queue_id,
                                 sizeof(TimeVal), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(verdict_task__end_timer__sink_msg_queue_id,
                                 sizeof(TimeVal), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(tc_channel__channel_msg_queue_id,
                                 sizeof(termina__box_t), 4U, status);

    }

}

static void termina__app__enable_protection(void) {
    
    ground_checker._lock_type.type = termina__resource_lock_type__mutex;
    ground_checker._lock_type.mutex.mutex_id = ground_checker__mutex_id;

    hk_subsystem._lock_type.type = termina__resource_lock_type__mutex;
    hk_subsystem._lock_type.mutex.mutex_id = hk_subsystem__mutex_id;

    tm_store._lock_type.type = termina__resource_lock_type__mutex;
    tm_store._lock_type.mutex.mutex_id = tm_store__mutex_id;

    tc_pool._lock_type.type = termina__resource_lock_type__irq;
    tc_pool._lock_type.irq.lock_id = tc_pool__irq_lock_id;

}

static void termina__app__init_channel_connections(void) {
    
    tc_channel.task_id = manager_task__task_id;
    tc_channel.task_msg_queue_id = manager_task__task_msg_queue_id;
    tc_channel.channel_msg_queue_id = tc_channel__channel_msg_queue_id;
    tc_channel.port_id = CManagerTask__in_tc_channel;

    manager_task.in_tc_channel = tc_channel__channel_msg_queue_id;

}

void termina__app__init(termina__error_code_t * const status) {
    
    *status = termina__error__none;

    termina__app__init_globals();

    termina__app__init_msg_queues(status);

    if (termina__error__none == *status) {
        
        termina__app__init_channel_connections();

        termina__app__init_pools(status);

    }

    if (termina__error__none == *status) {
        
        termina__app__init_mutexes(status);

    }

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
