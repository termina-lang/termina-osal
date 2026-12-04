
#include "resources/tm_store.h"

void CTMStore__lost(const termina__event_t * const termina__ev,
                    void * const termina__this, uint32_t * const count) {
    
    CTMStore * self = (CTMStore *)termina__this;

    termina__lock_t termina__lock = termina__resource__lock(&termina__ev->owner,
                                                            &self->_lock_type);

    *count = self->lost_tms;

    termina__resource__unlock(&termina__ev->owner, &self->_lock_type,
                              termina__lock);

    return;

}

void CTMStore__put(const termina__event_t * const termina__ev,
                   void * const termina__this,
                   const TMDescriptor * const packet) {
    
    CTMStore * self = (CTMStore *)termina__this;

    termina__lock_t termina__lock = termina__resource__lock(&termina__ev->owner,
                                                            &self->_lock_type);

    if (self->count < 32U) {
        
        const size_t slot = (size_t)(self->head + self->count) % 32U;

        self->tms[slot] = *packet;

        self->count = self->count + 1U;

    } else {
        
        self->lost_tms = self->lost_tms + 1U;

    }

    termina__resource__unlock(&termina__ev->owner, &self->_lock_type,
                              termina__lock);

    return;

}

void CTMStore__take(const termina__event_t * const termina__ev,
                    void * const termina__this, TMDescriptor * const packet,
                    _Bool * const got) {
    
    CTMStore * self = (CTMStore *)termina__this;

    termina__lock_t termina__lock = termina__resource__lock(&termina__ev->owner,
                                                            &self->_lock_type);

    *got = false;

    if (self->count > 0U) {
        
        *packet = self->tms[termina__check__array_index(32U, self->head)];

        self->head = (size_t)(self->head + 1U) % 32U;

        self->count = self->count - 1U;

        *got = true;

    }

    termina__resource__unlock(&termina__ev->owner, &self->_lock_type,
                              termina__lock);

    return;

}
