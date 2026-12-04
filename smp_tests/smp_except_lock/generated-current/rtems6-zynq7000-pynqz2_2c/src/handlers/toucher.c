
#include "handlers/toucher.h"

Status__i32 CToucher__on_irq(const termina__event_t * const termina__ev,
                             void * const termina__this,
                             const uint32_t termina__ignored__vector) {
    
    (void)termina__ignored__vector;

    CToucher * self = (CToucher *)termina__this;

    const Status__i32 status = { ._variant = Status__Success };

    self->slots_port.touch(termina__ev, self->slots_port._that, 2U, 0U);

    return status;

}
