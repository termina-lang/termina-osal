/**
 * @file
 * @ingroup termina__osal__shared
 *
 * @brief Test channels of a test build.
 */

#include <termina.h>
#include <termina/shared/msg_queue.h>

void termina__test__channel__pending(const termina__event_t * const termina__ev,
                                     const void * const termina__this,
                                     size_t * const n) {

    const termina__msg_queue_t * self = (const termina__msg_queue_t * const)termina__this;

    termina__error_code_t status = termina__error__none;

    (void)termina__ev; // The channel takes no lock.

    // There is one event per message.
    termina__msg_queue__get_pending(self->task_msg_queue_id, n, &status);

    if (termina__error__none != status) {

        termina__except__msg_queue_recv_error(self->task_msg_queue_id, status);

    }

}

void termina__test__channel__take(const termina__event_t * const termina__ev,
                                  void * const termina__this,
                                  termina__enum__Option_t * const variant,
                                  void * const element) {

    const termina__msg_queue_t * self = (const termina__msg_queue_t * const)termina__this;

    termina__error_code_t status = termina__error__none;

    termina__event_t event;

    _Bool received = false;

    (void)termina__ev; // The channel takes no lock.

    *variant = Option__None;

    // Takes the event of the oldest message.
    termina__msg_queue__try_recv(self->task_msg_queue_id, &event, &received, &status);

    if (termina__error__none != status) {

        termina__except__msg_queue_recv_error(self->task_msg_queue_id, status);

    }

    // A channel of unit type has no queue of messages.
    if (received && (TERMINA__ID__INVALID != self->channel_msg_queue_id)) {

        _Bool message_received = false;

        termina__msg_queue__try_recv(self->channel_msg_queue_id, element, &message_received, &status);

        if (termina__error__none != status) {

            termina__except__msg_queue_recv_error(self->channel_msg_queue_id, status);

        }

        if (false == message_received) {

            // An event without its message leaves the two queues out of step.
            termina__except__msg_queue_recv_error(self->channel_msg_queue_id,
                                                  termina__error__receive_failed);

        }

    }

    if (received) {

        *variant = Option__Some;

    }

}

void termina__test__channel__flush(const termina__msg_queue_t * const channel) {

    termina__error_code_t status = termina__error__none;

    // A channel of unit type has no queue of messages.
    if (TERMINA__ID__INVALID != channel->channel_msg_queue_id) {

        termina__shared__msg_queue__flush(channel->channel_msg_queue_id, &status);

    }

    if (termina__error__none == status) {

        termina__shared__msg_queue__flush(channel->task_msg_queue_id, &status);

    }

    if (termina__error__none != status) {

        termina__except__runtime_failure(0U, termina__runtime_operation__test_reset, status);

    }

}
