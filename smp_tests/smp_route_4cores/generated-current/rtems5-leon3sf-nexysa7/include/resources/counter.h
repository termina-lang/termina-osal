#ifndef RESOURCES__COUNTER_H__
#define RESOURCES__COUNTER_H__

#include <termina.h>

#include "lib/test.h"

typedef struct {
    termina__resource_lock_type_t _lock_type;
    uint32_t value;
} CCounter;

void CCounter__add(const termina__event_t * const termina__ev,
                   void * const termina__this, const uint32_t amount);

void CCounter__get(const termina__event_t * const termina__ev,
                   void * const termina__this, uint32_t * const value);

#endif
