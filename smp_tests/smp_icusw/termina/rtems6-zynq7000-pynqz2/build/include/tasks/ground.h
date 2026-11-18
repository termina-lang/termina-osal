#ifndef TASKS__GROUND_H__
#define TASKS__GROUND_H__

#include <termina.h>

#include "lib/test.h"
#include "lib/uplink.h"

#include "option.h"
#include "status.h"

typedef struct {
    termina__id_t _task_id;
    termina__id_t _task_msg_queue_id;
    termina__id_t timer;
    uint32_t sent;
    uint32_t ticks;
} CGroundTask;

void termina__task_entry__CGroundTask(void * const arg);

Status__i32 CGroundTask__tick(const termina__event_t * const termina__ev,
                              void * const termina__this,
                              const TimeVal termina__ignored__current_time);

#endif
