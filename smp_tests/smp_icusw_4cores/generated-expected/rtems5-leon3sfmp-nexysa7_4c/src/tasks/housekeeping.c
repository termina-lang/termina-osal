
#include "tasks/housekeeping.h"

Status__i32 CHKTask__hk_timeout(const termina__event_t * const termina__ev,
                                void * const termina__this,
                                const TimeVal termina__ignored__current_time) {
    
    (void)termina__ignored__current_time;

    CHKTask * self = (CHKTask *)termina__this;

    const Status__i32 status = { ._variant = Status__Success };

    test_expect_core(0U, 1U, 11U);

    self->hk_subsystem_port.hk_cycle(termina__ev,
                                     self->hk_subsystem_port._that);

    return status;

}

void termina__task_entry__CHKTask(void * const arg) {
    
    CHKTask * self = (CHKTask *)arg;

    termina__error_code_t status = termina__error__none;

    termina__event_t event;

    Status__i32 result;

    TimeVal hk_timeout__msg_data;

    for (;;) {
        
        termina__msg_queue__recv(self->_task_msg_queue_id, &event, &status);

        if (status != termina__error__none) {
            termina__except__msg_queue_recv_error(self->_task_msg_queue_id,
                                                  status);
        }

        switch (event.port_id) {
            
            case CHKTask__timer:

                termina__msg_queue__recv(self->timer,
                                         (void *)&hk_timeout__msg_data,
                                         &status);

                if (status != termina__error__none) {
                    termina__except__msg_queue_recv_error(self->timer, status);
                }

                result = CHKTask__hk_timeout(&event, self,
                                             hk_timeout__msg_data);

                if (result._variant != Status__Success) {
                    
                    ExceptSource source;
                    source._variant = ExceptSource__Task;
                    source.Task._0 = self->_task_id;

                    termina__except__action_failure(source, CHKTask__timer,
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
