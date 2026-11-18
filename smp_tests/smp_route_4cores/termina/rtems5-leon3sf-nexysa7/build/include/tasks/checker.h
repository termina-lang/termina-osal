#ifndef TASKS__CHECKER_H__
#define TASKS__CHECKER_H__

#include <termina.h>

#include "lib/test.h"
#include "resources/counter.h"
#include "tasks/raiser.h"

typedef struct {
    termina__id_t _task_id;
    termina__id_t _task_msg_queue_id;
    termina__id_t timer;
    struct {
        void * _that;
        void (* get)(const termina__event_t * const termina__ev,
                     void * const termina__this, uint32_t * const value);
    } irq_13_port;
    struct {
        void * _that;
        void (* get)(const termina__event_t * const termina__ev,
                     void * const termina__this, uint32_t * const value);
    } irq_12_port;
    struct {
        void * _that;
        void (* get)(const termina__event_t * const termina__ev,
                     void * const termina__this, uint32_t * const value);
    } irq_11_port;
    struct {
        void * _that;
        void (* get)(const termina__event_t * const termina__ev,
                     void * const termina__this, uint32_t * const value);
    } irq_10_port;
    _Bool checked;
} CChecker;

void termina__task_entry__CChecker(void * const arg);

Status__i32 CChecker__tick(const termina__event_t * const termina__ev,
                           void * const termina__this,
                           const TimeVal termina__ignored__now);

#endif
