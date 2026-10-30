
#include "resources/value.h"

void CValue__get(const termina__event_t * const termina__ev,
                 void * const termina__this, uint32_t * const value) {
    
    CValue * self = (CValue *)termina__this;

    termina__lock_t termina__lock = termina__resource__lock(&termina__ev->owner,
                                                            &self->_lock_type);

    *value = self->value;

    termina__resource__unlock(&termina__ev->owner, &self->_lock_type,
                              termina__lock);

    return;

}
