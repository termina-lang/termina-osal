#ifndef TASKS__BOOT_H__
#define TASKS__BOOT_H__

#include <termina.h>

#include "lib/test.h"

typedef struct {
    termina__id_t _task_id;
    termina__id_t _task_msg_queue_id;
    termina__id_t timer;
    _Bool checked;
} CBoot;

void termina__task_entry__CBoot(void * const arg);

Status__i32 CBoot__tick(const termina__event_t * const termina__ev,
                        void * const termina__this,
                        const TimeVal termina__ignored__now);

#endif
