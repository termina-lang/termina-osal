#ifndef TASKS__RAISER_H__
#define TASKS__RAISER_H__

#include <termina.h>

#include "lib/test.h"

typedef struct {
    termina__id_t _task_id;
    termina__id_t _task_msg_queue_id;
    termina__id_t timer;
    uint32_t rounds;
} CRaiser;

void termina__task_entry__CRaiser(void * const arg);

Status__i32 CRaiser__tick(const termina__event_t * const termina__ev,
                          void * const termina__this,
                          const TimeVal termina__ignored__now);

#endif
