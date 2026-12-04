
#include "tasks/raiser.h"

Status__i32 CRaiser__tick(const termina__event_t * const termina__ev,
                          void * const termina__this,
                          const TimeVal termina__ignored__now) {
    
    (void)termina__ev;
    (void)termina__ignored__now;

    CRaiser * self = (CRaiser *)termina__this;

    const Status__i32 status = { ._variant = Status__Success };

    if (self->rounds < 20U) {
        
        test_expect_core(0U, 0U, 60U);

        for (uint32_t n = 0U; n < 4U; n = n + 1U) {
            
            test_raise_irq(n);

        }

        self->rounds = self->rounds + 1U;

        test_note(1U, self->rounds);

    } else {
        
        test_done(1U);

    }

    return status;

}

void termina__task_entry__CRaiser(void * const arg) {
    
    CRaiser * self = (CRaiser *)arg;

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
            
            case CRaiser__timer:

                termina__msg_queue__recv(self->timer, (void *)&tick__msg_data,
                                         &status);

                if (status != termina__error__none) {
                    termina__except__msg_queue_recv_error(self->timer, status);
                }

                result = CRaiser__tick(&event, self, tick__msg_data);

                if (result._variant != Status__Success) {
                    
                    ExceptSource source;
                    source._variant = ExceptSource__Task;
                    source.Task._0 = self->_task_id;

                    termina__except__action_failure(source, CRaiser__timer,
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
