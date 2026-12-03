#ifndef RESOURCES__VALUE_H__
#define RESOURCES__VALUE_H__

#include <termina.h>

typedef struct {
    termina__resource_lock_type_t _lock_type;
    uint32_t value;
} CValue;

void CValue__get(const termina__event_t * const termina__ev,
                 void * const termina__this, uint32_t * const value);

#endif
