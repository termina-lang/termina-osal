#ifndef RESOURCES__TM_STORE_H__
#define RESOURCES__TM_STORE_H__

#include <termina.h>

#include "common/pus.h"

#include "option.h"
#include "status.h"

typedef struct {
    termina__resource_lock_type_t _lock_type;
    uint32_t lost_tms;
    size_t count;
    size_t head;
    TMDescriptor tms[32U];
} CTMStore;

void CTMStore__lost(const termina__event_t * const termina__ev,
                    void * const termina__this, uint32_t * const count);

void CTMStore__put(const termina__event_t * const termina__ev,
                   void * const termina__this,
                   const TMDescriptor * const packet);

void CTMStore__take(const termina__event_t * const termina__ev,
                    void * const termina__this, TMDescriptor * const packet,
                    _Bool * const got);

#endif
