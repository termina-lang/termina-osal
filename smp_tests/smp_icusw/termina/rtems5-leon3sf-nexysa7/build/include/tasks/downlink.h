#ifndef TASKS__DOWNLINK_H__
#define TASKS__DOWNLINK_H__

#include <termina.h>

#include "common/pus.h"
#include "lib/test.h"
#include "resources/ground_checker.h"
#include "resources/tm_store.h"

#include "option.h"
#include "status.h"

uint32_t key_word(const TMDescriptor * const packet);

typedef struct {
    termina__id_t _task_id;
    termina__id_t _task_msg_queue_id;
    termina__id_t timer;
    struct {
        void * _that;
        void (* receive)(const termina__event_t * const termina__ev,
                         void * const termina__this,
                         const TMDescriptor * const packet,
                         const uint32_t word);
    } ground_port;
    struct {
        void * _that;
        void (* take)(const termina__event_t * const termina__ev,
                      void * const termina__this, TMDescriptor * const packet,
                      _Bool * const got);
    } tm_store_port;
} CDownlinkTask;

void termina__task_entry__CDownlinkTask(void * const arg);

Status__i32 CDownlinkTask__downlink(const termina__event_t * const termina__ev,
                                    void * const termina__this,
                                    const TimeVal termina__ignored__current_time);

#endif
