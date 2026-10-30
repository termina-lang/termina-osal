#ifndef TASKS__USER_H__
#define TASKS__USER_H__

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
    uint32_t tag;
    uint32_t core;
} CUser;

void termina__task_entry__CUser(void * const arg);

Status__i32 CUser__tick(const termina__event_t * const termina__ev,
                        void * const termina__this,
                        const TimeVal termina__ignored__now);

#endif
