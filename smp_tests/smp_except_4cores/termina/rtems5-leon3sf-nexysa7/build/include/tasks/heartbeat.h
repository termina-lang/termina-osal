#ifndef TASKS__HEARTBEAT_H__
#define TASKS__HEARTBEAT_H__

#include <termina.h>

#include "lib/test.h"

typedef struct {
    termina__id_t _task_id;
    termina__id_t _task_msg_queue_id;
    termina__id_t go_in;
    uint32_t tag;
    uint32_t core;
    uint32_t steps;
} CHeartbeat;

void termina__task_entry__CHeartbeat(void * const arg);

Status__i32 CHeartbeat__start(const termina__event_t * const termina__ev,
                              void * const termina__this,
                              const uint32_t termina__ignored__go);

#endif
