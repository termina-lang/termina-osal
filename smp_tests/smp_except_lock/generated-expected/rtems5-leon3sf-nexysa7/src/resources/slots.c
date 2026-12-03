
#include "resources/slots.h"

void CSlots__touch(const termina__event_t * const termina__ev,
                   void * const termina__this, const size_t slot,
                   const uint32_t spin) {
    
    CSlots * self = (CSlots *)termina__this;

    termina__lock_t termina__lock = termina__resource__lock(&termina__ev->owner,
                                                            &self->_lock_type);

    test_spin(spin);

    const uint32_t previous = self->values[termina__check__array_index(4U,
                                                                       test_opaque(slot))];

    self->values[termina__check__array_index(4U,
                                             test_opaque(slot))] = previous + 1U;

    termina__resource__unlock(&termina__ev->owner, &self->_lock_type,
                              termina__lock);

    return;

}
