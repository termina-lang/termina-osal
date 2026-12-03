#ifndef RESOURCES__HK_SUBSYSTEM_H__
#define RESOURCES__HK_SUBSYSTEM_H__

#include <termina.h>

#include "common/pus.h"
#include "resources/sensor_array.h"
#include "resources/sys_data_pool.h"
#include "resources/tm_store.h"

#include "option.h"
#include "status.h"

uint32_t monitoring_limit(const size_t param);

typedef struct {
    termina__resource_lock_type_t _lock_type;
    struct {
        void * _that;
        void (* put)(const termina__event_t * const termina__ev,
                     void * const termina__this,
                     const TMDescriptor * const packet);
    } tm_store_port;
    struct {
        void * _that;
        void (* get_sensor_value)(const termina__event_t * const termina__ev,
                                  void * const termina__this, const size_t idx,
                                  const uint32_t sample,
                                  Option__u32 * const value);
    } sensor_array_port;
    struct {
        void * _that;
        void (* get_param)(const termina__event_t * const termina__ev,
                           void * const termina__this, const size_t idx,
                           Option__u32 * const value);
        void (* set_param)(const termina__event_t * const termina__ev,
                           void * const termina__this, const size_t idx,
                           const uint32_t value);
    } sys_data_pool_port;
    uint32_t mon_above;
    uint32_t mon_enabled;
    _Bool started;
    uint32_t samples;
    uint32_t report_count;
    _Bool reports_enabled;
    uint32_t interval_control;
    uint32_t interval;
} CHKSubsystem;

void CHKSubsystem__hk_cycle(const termina__event_t * const termina__ev,
                            void * const termina__this);

void CHKSubsystem__set_interval(const termina__event_t * const termina__ev,
                                void * const termina__this,
                                const uint32_t interval,
                                uint32_t * const result);

void CHKSubsystem__set_monitoring(const termina__event_t * const termina__ev,
                                  void * const termina__this,
                                  const uint32_t param, const _Bool enabled,
                                  uint32_t * const result);

void CHKSubsystem__set_reports(const termina__event_t * const termina__ev,
                               void * const termina__this, const _Bool enabled);

#endif
