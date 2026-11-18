
#include "tasks/consumer.h"

Status__i32 CConsumer__receive(const termina__event_t * const termina__ev,
                               void * const termina__this,
                               const uint32_t value) {
    
    (void)termina__ev;

    CConsumer * self = (CConsumer *)termina__this;

    const Status__i32 status = { ._variant = Status__Success };

    test_expect_core(0U, 1U, 2U);

    test_check(value == self->expected, 3U);

    test_note(2U, value);

    if (self->expected < 20U) {
        
        self->expected = self->expected + 1U;

    } else {
        
        test_done(2U);

    }

    return status;

}

void termina__task_entry__CConsumer(void * const arg) {
    
    CConsumer * self = (CConsumer *)arg;

    termina__error_code_t status = termina__error__none;

    termina__event_t event;

    Status__i32 result;

    uint32_t receive__msg_data;

    for (;;) {
        
        termina__msg_queue__recv(self->_task_msg_queue_id, &event, &status);

        if (status != termina__error__none) {
            termina__except__msg_queue_recv_error(self->_task_msg_queue_id,
                                                  status);
        }

        switch (event.port_id) {
            
            case CConsumer__seq_in:

                termina__msg_queue__recv(self->seq_in,
                                         (void *)&receive__msg_data, &status);

                if (status != termina__error__none) {
                    termina__except__msg_queue_recv_error(self->seq_in, status);
                }

                result = CConsumer__receive(&event, self, receive__msg_data);

                if (result._variant != Status__Success) {
                    
                    ExceptSource source;
                    source._variant = ExceptSource__Task;
                    source.Task._0 = self->_task_id;

                    termina__except__action_failure(source, CConsumer__seq_in,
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
