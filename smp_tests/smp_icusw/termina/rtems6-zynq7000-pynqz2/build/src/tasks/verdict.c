
#include "tasks/verdict.h"

Status__i32 CVerdictTask__final_check(const termina__event_t * const termina__ev,
                                      void * const termina__this,
                                      const TimeVal termina__ignored__current_time) {
    
    (void)termina__ignored__current_time;

    CVerdictTask * self = (CVerdictTask *)termina__this;

    const Status__i32 status = { ._variant = Status__Success };

    uint32_t lost = 0U;

    test_expect_core(0U, 1U, 15U);

    self->tm_store_port.lost(termina__ev, self->tm_store_port._that, &lost);

    self->ground_port.final_check(termina__ev, self->ground_port._that, lost);

    return status;

}

void termina__task_entry__CVerdictTask(void * const arg) {
    
    CVerdictTask * self = (CVerdictTask *)arg;

    termina__error_code_t status = termina__error__none;

    termina__event_t event;

    Status__i32 result;

    TimeVal final_check__msg_data;

    for (;;) {
        
        termina__msg_queue__recv(self->_task_msg_queue_id, &event, &status);

        if (status != termina__error__none) {
            termina__except__msg_queue_recv_error(self->_task_msg_queue_id,
                                                  status);
        }

        switch (event.port_id) {
            
            case CVerdictTask__end_timer:

                termina__msg_queue__recv(self->end_timer,
                                         (void *)&final_check__msg_data,
                                         &status);

                if (status != termina__error__none) {
                    termina__except__msg_queue_recv_error(self->end_timer,
                                                          status);
                }

                result = CVerdictTask__final_check(&event, self,
                                                   final_check__msg_data);

                if (result._variant != Status__Success) {
                    
                    ExceptSource source;
                    source._variant = ExceptSource__Task;
                    source.Task._0 = self->_task_id;

                    termina__except__action_failure(source,
                                                    CVerdictTask__end_timer,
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
