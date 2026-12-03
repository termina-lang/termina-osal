
#include "tasks/checker.h"

Status__i32 CChecker__tick(const termina__event_t * const termina__ev,
                           void * const termina__this,
                           const TimeVal termina__ignored__now) {
    
    (void)termina__ignored__now;

    CChecker * self = (CChecker *)termina__this;

    const Status__i32 status = { ._variant = Status__Success };

    if (self->checked == false) {
        
        uint32_t count_10 = 0U;

        uint32_t count_11 = 0U;

        uint32_t count_12 = 0U;

        uint32_t count_13 = 0U;

        test_expect_core(0U, 2U, 61U);

        self->irq_10_port.get(termina__ev, self->irq_10_port._that, &count_10);

        self->irq_11_port.get(termina__ev, self->irq_11_port._that, &count_11);

        self->irq_12_port.get(termina__ev, self->irq_12_port._that, &count_12);

        self->irq_13_port.get(termina__ev, self->irq_13_port._that, &count_13);

        test_log(10U, count_10);

        test_log(11U, count_11);

        test_log(12U, count_12);

        test_log(13U, count_13);

        test_check(count_10 == 20U, 70U);

        test_check(count_11 == 20U, 71U);

        test_check(count_12 == 20U, 72U);

        test_check(count_13 == 20U, 73U);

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
