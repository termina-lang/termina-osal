
#include <termina.h>

#include "app.h"

static void termina__app__init_tasks(termina__error_code_t * const status) {
    
    *status = termina__error__none;

    boot_task._task_id = boot_task__task_id;

    boot_task._task_msg_queue_id = boot_task__task_msg_queue_id;

    termina__task__init(boot_task__task_id, 10, 4096U,
                        &termina__task_entry__CBoot, &boot_task, boot_task__core, status);

}

static void termina__app__init_emitters(termina__error_code_t * const status) {
    
    termina__periodic_timer_connection_t timer_connection;

    *status = termina__error__none;

    timer_connection.type = termina__emitter_connection_type__task;
    timer_connection.task.task_msg_queue_id = boot_task__task_msg_queue_id;
    timer_connection.task.sink_msgq_id = boot_task__timer__sink_msg_queue_id;
    timer_connection.task.sink_port_id = CBoot__timer;

    boot_task.timer = boot_task__timer__sink_msg_queue_id;

    termina__periodic_timer__init(boot_timer__timer_id, boot_timer__emitter_id,
                                  &timer_connection, &boot_timer.period,
                                  status);

}

static void termina__app__init_msg_queues(termina__error_code_t * const status) {
    
    *status = termina__error__none;

    termina__msg_queue__init(boot_task__task_msg_queue_id,
                             sizeof(termina__event_t), 1U, status);

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(boot_task__timer__sink_msg_queue_id,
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
