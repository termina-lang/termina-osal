#ifndef TASKS__VERDICT_H__
#define TASKS__VERDICT_H__

#include <termina.h>

#include "lib/test.h"
#include "resources/ground_checker.h"
#include "resources/tm_store.h"

#include "option.h"
#include "status.h"

typedef struct {
    termina__id_t _task_id;
    termina__id_t _task_msg_queue_id;
    termina__id_t end_timer;
    struct {
        void * _that;
        void (* final_check)(const termina__event_t * const termina__ev,
                             void * const termina__this, const uint32_t lost);
    } ground_port;
    struct {
        void * _that;
        void (* lost)(const termina__event_t * const termina__ev,
                      void * const termina__this, uint32_t * const count);
    } tm_store_port;
} CVerdictTask;

void termina__task_entry__CVerdictTask(void * const arg);

Status__i32 CVerdictTask__final_check(const termina__event_t * const termina__ev,
                                      void * const termina__this,
                                      const TimeVal termina__ignored__current_time);

#endif
