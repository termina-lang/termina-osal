#ifndef RESOURCES__SYS_DATA_POOL_H__
#define RESOURCES__SYS_DATA_POOL_H__

#include <termina.h>

#include "option.h"
#include "status.h"

typedef struct {
    termina__resource_lock_type_t _lock_type;
    uint32_t param_values[10U];
} CSystemDataPool;

void CSystemDataPool__get_param(const termina__event_t * const termina__ev,
                                void * const termina__this, const size_t idx,
                                Option__u32 * const value);

void CSystemDataPool__set_param(const termina__event_t * const termina__ev,
                                void * const termina__this, const size_t idx,
                                const uint32_t value);

#endif
