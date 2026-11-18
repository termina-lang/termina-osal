#ifndef TASKS__MANAGER_H__
#define TASKS__MANAGER_H__

#include <termina.h>

#include "common/pus.h"
#include "lib/accept.h"
#include "lib/test.h"
#include "resources/hk_subsystem.h"
#include "resources/tm_store.h"

#include "option.h"
#include "status.h"

typedef struct {
    termina__id_t _task_id;
    termina__id_t _task_msg_queue_id;
    termina__id_t in_tc_channel;
    termina__allocator_t tc_pool_port;
    struct {
        void * _that;
        void (* set_interval)(const termina__event_t * const termina__ev,
                              void * const termina__this,
                              const uint32_t interval, uint32_t * const result);
        void (* set_monitoring)(const termina__event_t * const termina__ev,
                                void * const termina__this,
                                const uint32_t param, const _Bool enabled,
                                uint32_t * const result);
        void (* set_reports)(const termina__event_t * const termina__ev,
                             void * const termina__this, const _Bool enabled);
    } hk_subsystem_port;
    struct {
        void * _that;
        void (* put)(const termina__event_t * const termina__ev,
                     void * const termina__this,
                     const TMDescriptor * const packet);
    } tm_store_port;
} CManagerTask;

void termina__task_entry__CManagerTask(void * const arg);

Status__i32 CManagerTask__process_tc(const termina__event_t * const termina__ev,
                                     void * const termina__this,
                                     const termina__box_t tc);

#endif
