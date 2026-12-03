#ifndef RESOURCES__SLOTS_H__
#define RESOURCES__SLOTS_H__

#include <termina.h>

#include "lib/test.h"

typedef struct {
    termina__resource_lock_type_t _lock_type;
    uint32_t values[4U];
} CSlots;

void CSlots__touch(const termina__event_t * const termina__ev,
                   void * const termina__this, const size_t slot,
                   const uint32_t spin);

#endif
