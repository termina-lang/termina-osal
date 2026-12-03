#ifndef TASKS__WAITER_H__
#define TASKS__WAITER_H__

#include <termina.h>

#include "lib/test.h"
#include "resources/slots.h"

typedef struct {
    termina__id_t _task_id;
    termina__id_t _task_msg_queue_id;
    termina__id_t go_in;
    struct {
        void * _that;
        void (* touch)(const termina__event_t * const termina__ev,
                       void * const termina__this, const size_t slot,
                       const uint32_t spin);
    } slots_port;
    uint32_t steps;
} CWaiter;

void termina__task_entry__CWaiter(void * const arg);

Status__i32 CWaiter__start(const termina__event_t * const termina__ev,
                           void * const termina__this,
                           const uint32_t termina__ignored__go);

#endif
