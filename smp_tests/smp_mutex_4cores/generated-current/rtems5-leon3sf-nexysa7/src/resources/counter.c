
#include "resources/counter.h"

void CCounter__add(const termina__event_t * const termina__ev,
                   void * const termina__this, const uint32_t amount) {
    
    CCounter * self = (CCounter *)termina__this;

    termina__lock_t termina__lock = termina__resource__lock(&termina__ev->owner,
                                                            &self->_lock_type);

    const uint32_t old = self->value;

    test_spin(50U);

    self->value = old + amount;

    termina__resource__unlock(&termina__ev->owner, &self->_lock_type,
                              termina__lock);

    return;

}

void CCounter__get(const termina__event_t * const termina__ev,
                   void * const termina__this, uint32_t * const value) {
    
    CCounter * self = (CCounter *)termina__this;

    termina__lock_t termina__lock = termina__resource__lock(&termina__ev->owner,
                                                            &self->_lock_type);

    *value = self->value;

    termina__resource__unlock(&termina__ev->owner, &self->_lock_type,
                              termina__lock);

    return;

}
