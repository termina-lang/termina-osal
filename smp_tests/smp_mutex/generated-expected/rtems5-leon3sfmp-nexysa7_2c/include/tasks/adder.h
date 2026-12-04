#ifndef TASKS__ADDER_H__
#define TASKS__ADDER_H__

#include <termina.h>

#include "lib/test.h"
#include "resources/counter.h"

typedef struct {
    termina__id_t _task_id;
    termina__id_t _task_msg_queue_id;
    termina__id_t timer;
    struct {
        void * _that;
        void (* add)(const termina__event_t * const termina__ev,
                     void * const termina__this, const uint32_t amount);
    } counter_port;
    uint32_t done_id;
    uint32_t tag;
    uint32_t core;
    uint32_t rounds;
} CAdder;

void termina__task_entry__CAdder(void * const arg);

Status__i32 CAdder__tick(const termina__event_t * const termina__ev,
                         void * const termina__this,
                         const TimeVal termina__ignored__now);

#endif
