
#include "tasks/adder_a.h"

Status__i32 CAdderA__tick(const termina__event_t * const termina__ev,
                          void * const termina__this,
                          const TimeVal termina__ignored__now) {
    
    (void)termina__ignored__now;

    CAdderA * self = (CAdderA *)termina__this;

    const Status__i32 status = { ._variant = Status__Success };

    if (self->rounds < 50U) {
        
        TimeVal uptime = { .tv_sec = 0U, .tv_usec = 0U };

        test_expect_core(0U, 0U, 20U);

        for (uint32_t i = 0U; i < 200U; i = i + 1U) {
            
            self->counter_port.add(termina__ev, self->counter_port._that, 1U);

        }

        self->system_port.clock_get_uptime(termina__ev, &uptime);

        test_raise_irq(0U);

        self->rounds = self->rounds + 1U;

        test_note(1U, self->rounds);

    } else {
        
        test_done(1U);

    }

    return status;

}

void termina__task_entry__CAdderA(void * const arg) {
    
    CAdderA * self = (CAdderA *)arg;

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
            
            case CAdderA__timer:

                termina__msg_queue__recv(self->timer, (void *)&tick__msg_data,
                                         &status);

                if (status != termina__error__none) {
                    termina__except__msg_queue_recv_error(self->timer, status);
                }

                result = CAdderA__tick(&event, self, tick__msg_data);

                if (result._variant != Status__Success) {
                    
                    ExceptSource source;
                    source._variant = ExceptSource__Task;
                    source.Task._0 = self->_task_id;

                    termina__except__action_failure(source, CAdderA__timer,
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
