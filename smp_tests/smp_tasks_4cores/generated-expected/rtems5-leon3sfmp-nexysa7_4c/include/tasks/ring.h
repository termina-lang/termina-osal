#ifndef TASKS__RING_H__
#define TASKS__RING_H__

#include <termina.h>

#include "lib/test.h"

typedef struct {
    termina__id_t _task_id;
    termina__id_t _task_msg_queue_id;
    termina__out_port_t next_out;
    termina__id_t timer;
    uint32_t tag;
    uint32_t core;
    uint32_t count;
} CRingFirst;

void termina__task_entry__CRingFirst(void * const arg);

Status__i32 CRingFirst__tick(const termina__event_t * const termina__ev,
                             void * const termina__this,
                             const TimeVal termina__ignored__now);

typedef struct {
    termina__id_t _task_id;
    termina__id_t _task_msg_queue_id;
    termina__out_port_t next_out;
    termina__id_t value_in;
    uint32_t tag;
    uint32_t core;
} CRingMiddle;

void termina__task_entry__CRingMiddle(void * const arg);

Status__i32 CRingMiddle__pass(const termina__event_t * const termina__ev,
                              void * const termina__this, const uint32_t value);

typedef struct {
    termina__id_t _task_id;
    termina__id_t _task_msg_queue_id;
    termina__id_t value_in;
    uint32_t tag;
    uint32_t core;
    uint32_t expected;
} CRingLast;

void termina__task_entry__CRingLast(void * const arg);

Status__i32 CRingLast__receive(const termina__event_t * const termina__ev,
                               void * const termina__this,
                               const uint32_t value);

typedef struct {
    termina__id_t _task_id;
    termina__id_t _task_msg_queue_id;
    termina__id_t timer;
    uint32_t ticks;
} CIdle;

void termina__task_entry__CIdle(void * const arg);

Status__i32 CIdle__tick(const termina__event_t * const termina__ev,
                        void * const termina__this,
                        const TimeVal termina__ignored__now);

#endif
