#ifndef TASKS__ADDER_A_H__
#define TASKS__ADDER_A_H__

#include <termina.h>

#include "lib/test.h"
#include "resources/counter.h"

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
} CAdderA;

void termina__task_entry__CAdderA(void * const arg);

Status__i32 CAdderA__tick(const termina__event_t * const termina__ev,
                          void * const termina__this,
                          const TimeVal termina__ignored__now);

#endif
