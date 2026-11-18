
#include "tasks/faulty.h"

Status__i32 CFaulty__tick(const termina__event_t * const termina__ev,
                          void * const termina__this,
                          const TimeVal termina__ignored__now) {
    
    (void)termina__ignored__now;

    CFaulty * self = (CFaulty *)termina__this;

    const Status__i32 status = { ._variant = Status__Success };

    size_t slot = 0U;

    test_expect_core(0U, 2U, 50U);

    if (self->rounds == 25U) {
        
        test_note(1U, self->rounds);

        slot = 10U;

    }

    const uint32_t previous = self->values[termina__check__array_index(4U,
                                                                       test_opaque(slot))];

    self->values[termina__check__array_index(4U,
                                             test_opaque(slot))] = previous + 1U;

    self->rounds = self->rounds + 1U;

    if (self->rounds == 21U) {
        
        test_note(2U, self->rounds);

        termina__out_port__send(termina__ev, self->go_0_out,
                                (const void *)&self->rounds);

    } else if (self->rounds == 22U) {
        
        test_note(2U, self->rounds);

        termina__out_port__send(termina__ev, self->go_1_out,
                                (const void *)&self->rounds);

    } else if (self->rounds == 23U) {
        
        test_note(2U, self->rounds);

        termina__out_port__send(termina__ev, self->go_3_out,
                                (const void *)&self->rounds);

    } else {
        

    }

    return status;

}

void termina__task_entry__CFaulty(void * const arg) {
    
    CFaulty * self = (CFaulty *)arg;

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
            
            case CFaulty__timer:

                termina__msg_queue__recv(self->timer, (void *)&tick__msg_data,
                                         &status);

                if (status != termina__error__none) {
                    termina__except__msg_queue_recv_error(self->timer, status);
                }

                result = CFaulty__tick(&event, self, tick__msg_data);

                if (result._variant != Status__Success) {
                    
                    ExceptSource source;
                    source._variant = ExceptSource__Task;
                    source.Task._0 = self->_task_id;

                    termina__except__action_failure(source, CFaulty__timer,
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
