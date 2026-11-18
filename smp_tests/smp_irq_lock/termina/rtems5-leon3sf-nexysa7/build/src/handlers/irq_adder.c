
#include "handlers/irq_adder.h"

Status__i32 CIrqAdder__on_irq(const termina__event_t * const termina__ev,
                              void * const termina__this,
                              const uint32_t termina__ignored__vector) {
    
    (void)termina__ignored__vector;

    CIrqAdder * self = (CIrqAdder *)termina__this;

    const Status__i32 status = { ._variant = Status__Success };

    test_expect_core(1U, 0U, 24U);

    self->counter_port.add(termina__ev, self->counter_port._that, 1U);

    test_note(3U, 1U);

    return status;

}
