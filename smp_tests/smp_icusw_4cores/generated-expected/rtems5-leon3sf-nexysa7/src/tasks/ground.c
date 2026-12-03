
#include "tasks/ground.h"

Status__i32 CGroundTask__tick(const termina__event_t * const termina__ev,
                              void * const termina__this,
                              const TimeVal termina__ignored__current_time) {
    
    (void)termina__ev;
    (void)termina__ignored__current_time;

    CGroundTask * self = (CGroundTask *)termina__this;

    const Status__i32 status = { ._variant = Status__Success };

    test_expect_core(0U, 3U, 13U);

    self->ticks = self->ticks + 1U;

    if (self->sent < 11U) {
        
        if (self->ticks == uplink_time(self->sent)) {
            
            self->sent = self->sent + 1U;

            test_note(2U, self->sent);

            test_raise_irq(0U);

        }

    } else {
        
        test_done(1U);

    }

    return status;

}

void termina__task_entry__CGroundTask(void * const arg) {
    
    CGroundTask * self = (CGroundTask *)arg;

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
            
            case CGroundTask__timer:

                termina__msg_queue__recv(self->timer, (void *)&tick__msg_data,
                                         &status);

                if (status != termina__error__none) {
                    termina__except__msg_queue_recv_error(self->timer, status);
                }

                result = CGroundTask__tick(&event, self, tick__msg_data);

                if (result._variant != Status__Success) {
                    
                    ExceptSource source;
                    source._variant = ExceptSource__Task;
                    source.Task._0 = self->_task_id;

                    termina__except__action_failure(source, CGroundTask__timer,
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
