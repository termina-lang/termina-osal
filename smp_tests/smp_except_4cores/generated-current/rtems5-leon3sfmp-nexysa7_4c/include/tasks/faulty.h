#ifndef TASKS__FAULTY_H__
#define TASKS__FAULTY_H__

#include <termina.h>

#include "lib/test.h"

typedef struct {
    termina__id_t _task_id;
    termina__id_t _task_msg_queue_id;
    termina__out_port_t go_3_out;
    termina__out_port_t go_1_out;
    termina__out_port_t go_0_out;
    termina__id_t timer;
    uint32_t values[4U];
    uint32_t rounds;
} CFaulty;

void termina__task_entry__CFaulty(void * const arg);

Status__i32 CFaulty__tick(const termina__event_t * const termina__ev,
                          void * const termina__this,
                          const TimeVal termina__ignored__now);

#endif
