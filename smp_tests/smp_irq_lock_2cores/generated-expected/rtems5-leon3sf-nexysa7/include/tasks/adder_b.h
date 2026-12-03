#ifndef TASKS__ADDER_B_H__
#define TASKS__ADDER_B_H__

#include <termina.h>

#include "lib/test.h"
#include "resources/counter.h"
#include "tasks/adder_a.h"

typedef struct {
    termina__id_t _task_id;
    termina__id_t _task_msg_queue_id;
    termina__id_t timer;
    struct {
        void (* clock_get_uptime)(const termina__event_t * const termina__ev,
                                  TimeVal * const current_time);
    } system_port;
    struct {
        void * _that;
        void (* add)(const termina__event_t * const termina__ev,
                     void * const termina__this, const uint32_t amount);
    } counter_port;
    uint32_t rounds;
} CAdderB;

void termina__task_entry__CAdderB(void * const arg);

Status__i32 CAdderB__tick(const termina__event_t * const termina__ev,
                          void * const termina__this,
                          const TimeVal termina__ignored__now);

#endif
