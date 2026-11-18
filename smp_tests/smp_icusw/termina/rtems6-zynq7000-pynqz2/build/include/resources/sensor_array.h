#ifndef RESOURCES__SENSOR_ARRAY_H__
#define RESOURCES__SENSOR_ARRAY_H__

#include <termina.h>

#include "option.h"
#include "status.h"

typedef struct {
    termina__resource_lock_type_t _lock_type;
    uint32_t seed;
} CEmuSensorArray;

void CEmuSensorArray__get_sensor_value(const termina__event_t * const termina__ev,
                                       void * const termina__this,
                                       const size_t idx, const uint32_t sample,
                                       Option__u32 * const value);

#endif
