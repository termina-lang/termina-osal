
#include "tasks/producer.h"

Status__i32 CProducer__tick(const termina__event_t * const termina__ev,
                            void * const termina__this,
                            const TimeVal termina__ignored__now) {
    
    (void)termina__ignored__now;

    CProducer * self = (CProducer *)termina__this;

    const Status__i32 status = { ._variant = Status__Success };

    const uint32_t value = self->count;

    test_expect_core(0U, 0U, 1U);

    if (value < 20U) {
        
        self->count = value + 1U;

    } else {
        
        test_done(1U);

    }

    test_note(1U, value);

    termina__out_port__send(termina__ev, self->seq_out, (const void *)&value);

    return status;

}

void termina__task_entry__CProducer(void * const arg) {
    
    CProducer * self = (CProducer *)arg;

    termina__error_code_t status = termina__error__none;

    termina__event_t event;

    Status__i32 result;

    TimeVal tick__msg_data;

    for (;;) {
        
        termina__msg_queue__recv(self->_task_msg_queue_id, &event, &status);

        if (status != termina__error__none) {
            termina__except__msg_queue_recv_error(self->_task_msg_queue_id,
                                                  status);
        }

        switch (event.port_id) {
            
            case CProducer__timer:

                termina__msg_queue__recv(self->timer, (void *)&tick__msg_data,
                                         &status);

                if (status != termina__error__none) {
                    termina__except__msg_queue_recv_error(self->timer, status);
                }

                result = CProducer__tick(&event, self, tick__msg_data);

                if (result._variant != Status__Success) {
                    
                    ExceptSource source;
                    source._variant = ExceptSource__Task;
                    source.Task._0 = self->_task_id;

                    termina__except__action_failure(source, CProducer__timer,
                                                    result.Failure._0);

                }

                break;

            default:

                termina__except__runtime_failure(termina__runtime_operation__task_dispatch,
                                                 termina__error__invalid_id);

                break;

        }

    }

    return;

}
