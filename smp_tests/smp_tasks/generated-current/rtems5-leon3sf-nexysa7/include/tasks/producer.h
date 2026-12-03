#ifndef TASKS__PRODUCER_H__
#define TASKS__PRODUCER_H__

#include <termina.h>

#include "lib/test.h"

typedef struct {
    termina__id_t _task_id;
    termina__id_t _task_msg_queue_id;
    termina__out_port_t seq_out;
    termina__id_t timer;
    uint32_t count;
} CProducer;

void termina__task_entry__CProducer(void * const arg);

Status__i32 CProducer__tick(const termina__event_t * const termina__ev,
                            void * const termina__this,
                            const TimeVal termina__ignored__now);

#endif
