
#include "handlers/irq_counter.h"

Status__i32 CIrqCounter__on_irq(const termina__event_t * const termina__ev,
                                void * const termina__this,
                                const uint32_t termina__ignored__vector) {
    
    (void)termina__ignored__vector;

    CIrqCounter * self = (CIrqCounter *)termina__this;

    const Status__i32 status = { ._variant = Status__Success };

    test_expect_core(1U, self->expected_core, self->core_tag);

    test_note(self->core_tag, self->expected_core);

    self->counter_port.add(termina__ev, self->counter_port._that, 1U);

    return status;

}
