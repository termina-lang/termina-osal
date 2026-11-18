
#include "handlers/tc_receiver.h"

Status__i32 CTCReceiver__receive_tc(const termina__event_t * const termina__ev,
                                    void * const termina__this,
                                    const uint32_t termina__ignored__vector) {
    
    (void)termina__ignored__vector;

    CTCReceiver * self = (CTCReceiver *)termina__this;

    Status__i32 status = { ._variant = Status__Success };

    Option__box opt_tc = { ._variant = Option__None };

    test_expect_core(1U, 0U, 14U);

    self->tc_pool_port.alloc(termina__ev, self->tc_pool_port._that, &opt_tc);

    if (opt_tc._variant == Option__Some) {
        
        const termina__box_t tc = opt_tc.Some._0;

        uplink_tc(self->next, (TCDescriptor *)tc.data);

        self->next = self->next + 1U;

        termina__out_port__send(termina__ev, self->tc_channel_out,
                                (const void *)&tc);

    } else {
        
        status._variant = Status__Failure;
        status.Failure._0 = -(1L);

    }

    return status;

}
