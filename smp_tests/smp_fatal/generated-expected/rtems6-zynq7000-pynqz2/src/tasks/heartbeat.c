
#include "tasks/heartbeat.h"

Status__i32 CHeartbeat__start(const termina__event_t * const termina__ev,
                              void * const termina__this,
                              const uint32_t termina__ignored__go) {
    
    (void)termina__ev;
    (void)termina__ignored__go;

    CHeartbeat * self = (CHeartbeat *)termina__this;

    const Status__i32 status = { ._variant = Status__Success };

    test_expect_core(0U, 1U, 51U);

    test_fatal_peer();

    for (uint32_t step = 0U; step < 400U; step = step + 1U) {
        
        test_spin(200000U);

        test_log(2U, step);

        self->steps = self->steps + 1U;

    }

    return status;

}

void termina__task_entry__CHeartbeat(void * const arg) {
    
    CHeartbeat * self = (CHeartbeat *)arg;

    termina__error_code_t status = termina__error__none;

    termina__event_t event;

    Status__i32 result;

    uint32_t start__msg_data;

    for (;;) {
        
        termina__msg_queue__recv(self->_task_msg_queue_id, &event, &status);

        if (status != termina__error__none) {
            termina__except__msg_queue_recv_error(self->_task_msg_queue_id,
                                                  status);
        }

        switch (event.port_id) {
            
            case CHeartbeat__go_in:

                termina__msg_queue__recv(self->go_in, (void *)&start__msg_data,
                                         &status);

                if (status != termina__error__none) {
                    termina__except__msg_queue_recv_error(self->go_in, status);
                }

                result = CHeartbeat__start(&event, self, start__msg_data);

                if (result._variant != Status__Success) {
                    
                    ExceptSource source;
                    source._variant = ExceptSource__Task;
                    source.Task._0 = self->_task_id;

                    termina__except__action_failure(source, CHeartbeat__go_in,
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
