#ifndef TASKS__HOUSEKEEPING_H__
#define TASKS__HOUSEKEEPING_H__

#include <termina.h>

#include "lib/test.h"
#include "resources/hk_subsystem.h"

#include "option.h"
#include "status.h"

typedef struct {
    termina__id_t _task_id;
    termina__id_t _task_msg_queue_id;
    termina__id_t timer;
    struct {
        void * _that;
        void (* hk_cycle)(const termina__event_t * const termina__ev,
                          void * const termina__this);
    } hk_subsystem_port;
} CHKTask;

void termina__task_entry__CHKTask(void * const arg);

Status__i32 CHKTask__hk_timeout(const termina__event_t * const termina__ev,
                                void * const termina__this,
                                const TimeVal termina__ignored__current_time);

#endif
