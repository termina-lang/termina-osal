
#include "tasks/checker.h"

Status__i32 CChecker__tick(const termina__event_t * const termina__ev,
                           void * const termina__this,
                           const TimeVal termina__ignored__now) {
    
    (void)termina__ignored__now;

    CChecker * self = (CChecker *)termina__this;

    const Status__i32 status = { ._variant = Status__Success };

    if (self->checked == false) {
        
        uint32_t on_core_1 = 0U;

        uint32_t on_core_0 = 0U;

        test_expect_core(0U, 1U, 61U);

        self->core_1_port.get(termina__ev, self->core_1_port._that, &on_core_1);

        self->core_0_port.get(termina__ev, self->core_0_port._that, &on_core_0);

        test_log(1U, on_core_1);

        test_log(2U, on_core_0);

        test_check(on_core_1 == 20U, 66U);

        test_check(on_core_0 == 20U, 67U);

        self->checked = true;

        test_done(2U);

    }

    return status;

}

void termina__task_entry__CChecker(void * const arg) {
    
    CChecker * self = (CChecker *)arg;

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
            
            case CChecker__timer:

                termina__msg_queue__recv(self->timer, (void *)&tick__msg_data,
                                         &status);

                if (status != termina__error__none) {
                    termina__except__msg_queue_recv_error(self->timer, status);
                }

                result = CChecker__tick(&event, self, tick__msg_data);

                if (result._variant != Status__Success) {
                    
                    ExceptSource source;
                    source._variant = ExceptSource__Task;
                    source.Task._0 = self->_task_id;

                    termina__except__action_failure(source, CChecker__timer,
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
