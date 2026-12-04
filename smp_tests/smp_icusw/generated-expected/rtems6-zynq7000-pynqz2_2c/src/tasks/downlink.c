
#include "tasks/downlink.h"

uint32_t key_word(const TMDescriptor * const packet) {
    
    uint32_t word;

    if (packet->service == 3U) {
        
        word = packet->data[2U];

    } else if (packet->service == 5U && packet->subtype == 4U) {
        
        word = packet->data[1U];

    } else {
        
        word = packet->data[0U];

    }

    return word;

}

Status__i32 CDownlinkTask__downlink(const termina__event_t * const termina__ev,
                                    void * const termina__this,
                                    const TimeVal termina__ignored__current_time) {
    
    (void)termina__ignored__current_time;

    CDownlinkTask * self = (CDownlinkTask *)termina__this;

    const Status__i32 status = { ._variant = Status__Success };

    TMDescriptor packet = { .data = { 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U,
                                      0U, 0U }, .data_len = 0U, .service = 0U,
                            .subtype = 0U };

    _Bool got = true;

    test_expect_core(0U, 1U, 12U);

    for (uint32_t n = 0U; n < 16U; n = n + 1U) {
        
        if (got) {
            
            self->tm_store_port.take(termina__ev, self->tm_store_port._that,
                                     &packet, &got);

            if (got) {
                
                self->ground_port.receive(termina__ev, self->ground_port._that,
                                          &packet, key_word(&packet));

            }

        }

    }

    return status;

}

void termina__task_entry__CDownlinkTask(void * const arg) {
    
    CDownlinkTask * self = (CDownlinkTask *)arg;

    termina__error_code_t status = termina__error__none;

    termina__event_t event;

    Status__i32 result;

    TimeVal downlink__msg_data;

    for (;;) {
        
        termina__msg_queue__recv(self->_task_msg_queue_id, &event, &status);

        if (status != termina__error__none) {
            termina__except__msg_queue_recv_error(self->_task_msg_queue_id,
                                                  status);
        }

        switch (event.port_id) {
            
            case CDownlinkTask__timer:

                termina__msg_queue__recv(self->timer,
                                         (void *)&downlink__msg_data, &status);

                if (status != termina__error__none) {
                    termina__except__msg_queue_recv_error(self->timer, status);
                }

                result = CDownlinkTask__downlink(&event, self,
                                                 downlink__msg_data);

                if (result._variant != Status__Success) {
                    
                    ExceptSource source;
                    source._variant = ExceptSource__Task;
                    source.Task._0 = self->_task_id;

                    termina__except__action_failure(source,
                                                    CDownlinkTask__timer,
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
