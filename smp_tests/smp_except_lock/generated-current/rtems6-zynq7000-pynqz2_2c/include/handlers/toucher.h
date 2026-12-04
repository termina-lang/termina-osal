#ifndef HANDLERS__TOUCHER_H__
#define HANDLERS__TOUCHER_H__

#include <termina.h>

#include "resources/slots.h"

typedef struct {
    termina__id_t _handler_id;
    struct {
        void * _that;
        void (* touch)(const termina__event_t * const termina__ev,
                       void * const termina__this, const size_t slot,
                       const uint32_t spin);
    } slots_port;
} CToucher;

Status__i32 CToucher__on_irq(const termina__event_t * const termina__ev,
                             void * const termina__this,
                             const uint32_t termina__ignored__vector);

#endif
