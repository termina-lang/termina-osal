
#include "tasks/ring.h"

Status__i32 CRingFirst__tick(const termina__event_t * const termina__ev,
                             void * const termina__this,
                             const TimeVal termina__ignored__now) {
    
    (void)termina__ignored__now;

    CRingFirst * self = (CRingFirst *)termina__this;

    const Status__i32 status = { ._variant = Status__Success };

    const uint32_t value = self->count;

    test_expect_core(0U, self->core, self->tag);

    if (value < 20U) {
        
        self->count = value + 1U;

    } else {
        
        test_done(1U);

    }

    test_note(self->tag, value);

    termina__out_port__send(termina__ev, self->next_out, (const void *)&value);

    return status;

}

void termina__task_entry__CRingFirst(void * const arg) {
    
    CRingFirst * self = (CRingFirst *)arg;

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
            
            case CRingFirst__timer:

                termina__msg_queue__recv(self->timer, (void *)&tick__msg_data,
                                         &status);

                if (status != termina__error__none) {
                    termina__except__msg_queue_recv_error(self->timer, status);
                }

                result = CRingFirst__tick(&event, self, tick__msg_data);

                if (result._variant != Status__Success) {
                    
                    ExceptSource source;
                    source._variant = ExceptSource__Task;
                    source.Task._0 = self->_task_id;

                    termina__except__action_failure(source, CRingFirst__timer,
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

Status__i32 CRingMiddle__pass(const termina__event_t * const termina__ev,
                              void * const termina__this,
                              const uint32_t value) {
    
    CRingMiddle * self = (CRingMiddle *)termina__this;

    const Status__i32 status = { ._variant = Status__Success };

    test_expect_core(0U, self->core, self->tag);

    test_note(self->tag, value);

    termina__out_port__send(termina__ev, self->next_out, (const void *)&value);

    return status;

}

void termina__task_entry__CRingMiddle(void * const arg) {
    
    CRingMiddle * self = (CRingMiddle *)arg;

    termina__error_code_t status = termina__error__none;

    termina__event_t event;

    Status__i32 result;

    uint32_t pass__msg_data;

    for (;;) {
        
        termina__msg_queue__recv(self->_task_msg_queue_id, &event, &status);

        if (status != termina__error__none) {
            termina__except__msg_queue_recv_error(self->_task_msg_queue_id,
                                                  status);
        }

        switch (event.port_id) {
            
            case CRingMiddle__value_in:

                termina__msg_queue__recv(self->value_in,
                                         (void *)&pass__msg_data, &status);

                if (status != termina__error__none) {
                    termina__except__msg_queue_recv_error(self->value_in,
                                                          status);
                }

                result = CRingMiddle__pass(&event, self, pass__msg_data);

                if (result._variant != Status__Success) {
                    
                    ExceptSource source;
                    source._variant = ExceptSource__Task;
                    source.Task._0 = self->_task_id;

                    termina__except__action_failure(source,
                                                    CRingMiddle__value_in,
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

Status__i32 CRingLast__receive(const termina__event_t * const termina__ev,
                               void * const termina__this,
                               const uint32_t value) {
    
    (void)termina__ev;

    CRingLast * self = (CRingLast *)termina__this;

    const Status__i32 status = { ._variant = Status__Success };

    test_expect_core(0U, self->core, self->tag);

    test_check(value == self->expected, 6U);

    test_note(self->tag, value);

    if (self->expected < 20U) {
        
        self->expected = self->expected + 1U;

    } else {
        
        test_done(2U);

    }

    return status;

}

void termina__task_entry__CRingLast(void * const arg) {
    
    CRingLast * self = (CRingLast *)arg;

    termina__error_code_t status = termina__error__none;

    termina__event_t event;

    Status__i32 result;

    uint32_t receive__msg_data;

    for (;;) {
        
        termina__msg_queue__recv(self->_task_msg_queue_id, &event, &status);

        if (status != termina__error__none) {
            termina__except__msg_queue_recv_error(self->_task_msg_queue_id,
                                                  status);
        }

        switch (event.port_id) {
            
            case CRingLast__value_in:

                termina__msg_queue__recv(self->value_in,
                                         (void *)&receive__msg_data, &status);

                if (status != termina__error__none) {
                    termina__except__msg_queue_recv_error(self->value_in,
                                                          status);
                }

                result = CRingLast__receive(&event, self, receive__msg_data);

                if (result._variant != Status__Success) {
                    
                    ExceptSource source;
                    source._variant = ExceptSource__Task;
                    source.Task._0 = self->_task_id;

                    termina__except__action_failure(source, CRingLast__value_in,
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

Status__i32 CIdle__tick(const termina__event_t * const termina__ev,
                        void * const termina__this,
                        const TimeVal termina__ignored__now) {
    
    (void)termina__ev;
    (void)termina__ignored__now;

    CIdle * self = (CIdle *)termina__this;

    const Status__i32 status = { ._variant = Status__Success };

    self->ticks = self->ticks + 1U;

    return status;

}

void termina__task_entry__CIdle(void * const arg) {
    
    CIdle * self = (CIdle *)arg;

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
            
            case CIdle__timer:

                termina__msg_queue__recv(self->timer, (void *)&tick__msg_data,
                                         &status);

                if (status != termina__error__none) {
                    termina__except__msg_queue_recv_error(self->timer, status);
                }

                result = CIdle__tick(&event, self, tick__msg_data);

                if (result._variant != Status__Success) {
                    
                    ExceptSource source;
                    source._variant = ExceptSource__Task;
                    source.Task._0 = self->_task_id;

                    termina__except__action_failure(source, CIdle__timer,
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
