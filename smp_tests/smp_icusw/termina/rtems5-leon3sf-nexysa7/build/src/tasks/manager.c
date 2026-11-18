
#include "tasks/manager.h"

Status__i32 CManagerTask__process_tc(const termina__event_t * const termina__ev,
                                     void * const termina__this,
                                     const termina__box_t tc) {
    
    CManagerTask * self = (CManagerTask *)termina__this;

    const Status__i32 status = { ._variant = Status__Success };

    test_expect_core(0U, 0U, 10U);

    test_note(1U, (*(TCDescriptor *)tc.data).seq);

    const Status__u32 tc_accept = accept_tc((TCDescriptor *)tc.data);

    if (tc_accept._variant == Status__Failure) {
        
        const uint32_t code = tc_accept.Failure._0;

        const TMDescriptor packet = verification_tm(2U,
                                                    (*(TCDescriptor *)tc.data).seq,
                                                    code);

        self->tm_store_port.put(termina__ev, self->tm_store_port._that,
                                &packet);

    } else {
        
        const TMDescriptor accepted = verification_tm(1U,
                                                      (*(TCDescriptor *)tc.data).seq,
                                                      0U);

        self->tm_store_port.put(termina__ev, self->tm_store_port._that,
                                &accepted);

        uint32_t result = 0U;

        if ((*(TCDescriptor *)tc.data).service == 17U) {
            
            const TMDescriptor alive = { .data = { 0U, 0U, 0U, 0U, 0U, 0U, 0U,
                                                   0U, 0U, 0U, 0U, 0U },
                                         .data_len = 0U, .service = 17U,
                                         .subtype = 2U };

            self->tm_store_port.put(termina__ev, self->tm_store_port._that,
                                    &alive);

        } else if ((*(TCDescriptor *)tc.data).service == 3U) {
            
            if ((*(TCDescriptor *)tc.data).subtype == 5U) {
                
                self->hk_subsystem_port.set_reports(termina__ev,
                                                    self->hk_subsystem_port._that,
                                                    true);

            } else if ((*(TCDescriptor *)tc.data).subtype == 6U) {
                
                self->hk_subsystem_port.set_reports(termina__ev,
                                                    self->hk_subsystem_port._that,
                                                    false);

            } else {
                
                self->hk_subsystem_port.set_interval(termina__ev,
                                                     self->hk_subsystem_port._that,
                                                     (*(TCDescriptor *)tc.data).data[0U],
                                                     &result);

            }

        } else {
            
            const _Bool enable = (*(TCDescriptor *)tc.data).subtype == 1U;

            self->hk_subsystem_port.set_monitoring(termina__ev,
                                                   self->hk_subsystem_port._that,
                                                   (*(TCDescriptor *)tc.data).data[0U],
                                                   enable, &result);

        }

        if (result == 0U) {
            
            const TMDescriptor done = verification_tm(7U,
                                                      (*(TCDescriptor *)tc.data).seq,
                                                      0U);

            self->tm_store_port.put(termina__ev, self->tm_store_port._that,
                                    &done);

        } else {
            
            const TMDescriptor failed = verification_tm(8U,
                                                        (*(TCDescriptor *)tc.data).seq,
                                                        result);

            self->tm_store_port.put(termina__ev, self->tm_store_port._that,
                                    &failed);

        }

    }

    self->tc_pool_port.free(termina__ev, self->tc_pool_port._that, tc);

    return status;

}

void termina__task_entry__CManagerTask(void * const arg) {
    
    CManagerTask * self = (CManagerTask *)arg;

    termina__error_code_t status = termina__error__none;

    termina__event_t event;

    Status__i32 result;

    termina__box_t process_tc__msg_data;

    for (;;) {
        
        termina__msg_queue__recv(self->_task_msg_queue_id, &event, &status);

        if (status != termina__error__none) {
            termina__except__msg_queue_recv_error(self->_task_msg_queue_id,
                                                  status);
        }

        switch (event.port_id) {
            
            case CManagerTask__in_tc_channel:

                termina__msg_queue__recv(self->in_tc_channel,
                                         (void *)&process_tc__msg_data,
                                         &status);

                if (status != termina__error__none) {
                    termina__except__msg_queue_recv_error(self->in_tc_channel,
                                                          status);
                }

                result = CManagerTask__process_tc(&event, self,
                                                  process_tc__msg_data);

                if (result._variant != Status__Success) {
                    
                    ExceptSource source;
                    source._variant = ExceptSource__Task;
                    source.Task._0 = self->_task_id;

                    termina__except__action_failure(source,
                                                    CManagerTask__in_tc_channel,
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
