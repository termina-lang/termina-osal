
#include "tasks/adder.h"

Status__i32 CAdder__tick(const termina__event_t * const termina__ev,
                         void * const termina__this,
                         const TimeVal termina__ignored__now) {
    
    (void)termina__ignored__now;

    CAdder * self = (CAdder *)termina__this;

    const Status__i32 status = { ._variant = Status__Success };

    if (self->rounds < 20U) {
        
        test_expect_core(0U, self->core, self->tag);

        for (uint32_t i = 0U; i < 100U; i = i + 1U) {
            
            self->counter_port.add(termina__ev, self->counter_port._that, 1U);

        }

        self->rounds = self->rounds + 1U;

        test_note(self->tag, self->rounds);

    } else {
        
        test_done(self->done_id);

    }

    return status;

}

void termina__task_entry__CAdder(void * const arg) {
    
    CAdder * self = (CAdder *)arg;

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
            
            case CAdder__timer:

                termina__msg_queue__recv(self->timer, (void *)&tick__msg_data,
                                         &status);

                if (status != termina__error__none) {
                    termina__except__msg_queue_recv_error(self->timer, status);
                }

                result = CAdder__tick(&event, self, tick__msg_data);

                if (result._variant != Status__Success) {
                    
                    ExceptSource source;
                    source._variant = ExceptSource__Task;
                    source.Task._0 = self->_task_id;

                    termina__except__action_failure(source, CAdder__timer,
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
