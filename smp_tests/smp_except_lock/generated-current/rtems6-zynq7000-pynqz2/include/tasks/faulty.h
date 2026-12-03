#ifndef TASKS__FAULTY_H__
#define TASKS__FAULTY_H__

#include <termina.h>

#include "lib/test.h"
#include "resources/slots.h"

typedef struct {
    termina__id_t _task_id;
    termina__id_t _task_msg_queue_id;
    termina__out_port_t go_out;
    termina__id_t timer;
    struct {
        void * _that;
        void (* touch)(const termina__event_t * const termina__ev,
                       void * const termina__this, const size_t slot,
                       const uint32_t spin);
    } slots_port;
    uint32_t rounds;
} CFaulty;

void termina__task_entry__CFaulty(void * const arg);

Status__i32 CFaulty__tick(const termina__event_t * const termina__ev,
                          void * const termina__this,
                          const TimeVal termina__ignored__now);

#endif
