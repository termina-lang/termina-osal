#ifndef HANDLERS__FAULT_H__
#define HANDLERS__FAULT_H__

#include <termina.h>

#include "lib/test.h"

typedef struct {
    termina__id_t _handler_id;
    uint32_t count;
} CFault;

void CFault__on_fault(const termina__event_t * const termina__ev,
                      void * const termina__this,
                      const Exception termina__ignored__e);

#endif
