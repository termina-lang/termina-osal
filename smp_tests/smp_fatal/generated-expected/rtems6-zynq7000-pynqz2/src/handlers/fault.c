
#include "handlers/fault.h"

void CFault__on_fault(const termina__event_t * const termina__ev,
                      void * const termina__this,
                      const Exception termina__ignored__e) {
    
    (void)termina__ev;
    (void)termina__ignored__e;

    CFault * self = (CFault *)termina__this;

    self->count = self->count + 1U;

    test_except_mark();

    test_fatal_handler();

    test_note(3U, self->count);

    test_spin(2000000U);

    test_done(9U);

    return;

}
