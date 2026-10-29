#ifndef TASKS__CONSUMER_H__
#define TASKS__CONSUMER_H__

#include <termina.h>

#include "lib/test.h"

typedef struct {
    termina__id_t _task_id;
    termina__id_t _task_msg_queue_id;
    termina__id_t seq_in;
    uint32_t expected;
} CConsumer;

void termina__task_entry__CConsumer(void * const arg);

Status__i32 CConsumer__receive(const termina__event_t * const termina__ev,
                               void * const termina__this,
                               const uint32_t value);

#endif
