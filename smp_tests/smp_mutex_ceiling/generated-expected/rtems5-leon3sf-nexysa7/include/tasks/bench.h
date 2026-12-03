#ifndef TASKS__BENCH_H__
#define TASKS__BENCH_H__

#include <termina.h>

#include "lib/test.h"
#include "resources/value.h"

typedef struct {
    termina__id_t _task_id;
    termina__id_t _task_msg_queue_id;
    termina__id_t timer;
    struct {
        void * _that;
        void (* get)(const termina__event_t * const termina__ev,
                     void * const termina__this, uint32_t * const value);
    } value_port;
    uint32_t done_id;
    uint32_t tag_bench;
    uint32_t ceiling;
    uint32_t mutex_id;
    uint32_t tag_core;
    uint32_t core;
    _Bool done;
} CBench;

void termina__task_entry__CBench(void * const arg);

Status__i32 CBench__tick(const termina__event_t * const termina__ev,
                         void * const termina__this,
                         const TimeVal termina__ignored__now);

#endif
