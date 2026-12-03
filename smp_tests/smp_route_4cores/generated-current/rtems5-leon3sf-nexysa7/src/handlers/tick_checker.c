
#include "handlers/tick_checker.h"

Status__i32 CTickChecker__on_tick(const termina__event_t * const termina__ev,
                                  void * const termina__this,
                                  const TimeVal termina__ignored__now) {
    
    (void)termina__ev;
    (void)termina__ignored__now;

    CTickChecker * self = (CTickChecker *)termina__this;

    const Status__i32 status = { ._variant = Status__Success };

    test_expect_core(2U, self->expected_core, self->core_tag);

    test_note(self->core_tag, self->expected_core);

    return status;

}
