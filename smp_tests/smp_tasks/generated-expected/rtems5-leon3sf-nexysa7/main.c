
#include <termina.h>

#include "app.h"

static void termina__app__init_tasks(termina__error_code_t * const status) {
    
    *status = termina__error__none;

    consumer_task._task_id = consumer_task__task_id;

    consumer_task._task_msg_queue_id = consumer_task__task_msg_queue_id;

    termina__task__init(consumer_task__task_id, 20, 4096U,
                        &termina__task_entry__CConsumer, &consumer_task,
                        consumer_task__core, status);

    if (termina__error__none == *status) {
        
        producer_task._task_id = producer_task__task_id;

        producer_task._task_msg_queue_id = producer_task__task_msg_queue_id;

        termina__task__init(producer_task__task_id, 10, 4096U,
                            &termina__task_entry__CProducer, &producer_task,
                            producer_task__core, status);

    }

    if (termina__error__none == *status) {
        
        ticker_task._task_id = ticker_task__task_id;

        ticker_task._task_msg_queue_id = ticker_task__task_msg_queue_id;

        termina__task__init(ticker_task__task_id, 30, 4096U,
                            &termina__task_entry__CTicker, &ticker_task,
                            ticker_task__core, status);

    }

}

static void termina__app__init_emitters(termina__error_code_t * const status) {
    
    termina__periodic_timer_connection_t timer_connection;

    *status = termina__error__none;

    timer_connection.type = termina__emitter_connection_type__task;
    timer_connection.task.task_msg_queue_id = producer_task__task_msg_queue_id;
    timer_connection.task.sink_msgq_id = producer_task__timer__sink_msg_queue_id;
    timer_connection.task.sink_port_id = CProducer__timer;

    producer_task.timer = producer_task__timer__sink_msg_queue_id;

    termina__periodic_timer__init(producer_timer__timer_id,
                                  producer_timer__emitter_id, &timer_connection,
                                  &producer_timer.period, status);

    if (termina__error__none == *status) {
        
        timer_connection.type = termina__emitter_connection_type__task;
        timer_connection.task.task_msg_queue_id = ticker_task__task_msg_queue_id;
        timer_connection.task.sink_msgq_id = ticker_task__timer__sink_msg_queue_id;
        timer_connection.task.sink_port_id = CTicker__timer;

        ticker_task.timer = ticker_task__timer__sink_msg_queue_id;

        termina__periodic_timer__init(ticker_timer__timer_id,
                                      ticker_timer__emitter_id,
                                      &timer_connection, &ticker_timer.period,
                                      status);

    }

}

static void termina__app__init_msg_queues(termina__error_code_t * const status) {
    
    *status = termina__error__none;

    termina__msg_queue__init(ticker_task__task_msg_queue_id,
                             sizeof(termina__event_t), 1U, status);

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(producer_task__task_msg_queue_id,
                                 sizeof(termina__event_t), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(consumer_task__task_msg_queue_id,
                                 sizeof(termina__event_t), 8U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(producer_task__timer__sink_msg_queue_id,
                                 sizeof(TimeVal), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(ticker_task__timer__sink_msg_queue_id,
                                 sizeof(TimeVal), 1U, status);

    }

    if (termina__error__none == *status) {
        
        termina__msg_queue__init(seq_channel__channel_msg_queue_id,
                                 sizeof(uint32_t), 8U, status);

    }

}

static void termina__app__init_channel_connections(void) {
    
    seq_channel.task_id = consumer_task__task_id;
    seq_channel.task_msg_queue_id = consumer_task__task_msg_queue_id;
    seq_channel.channel_msg_queue_id = seq_channel__channel_msg_queue_id;
    seq_channel.port_id = CConsumer__seq_in;

    consumer_task.seq_in = seq_channel__channel_msg_queue_id;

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
