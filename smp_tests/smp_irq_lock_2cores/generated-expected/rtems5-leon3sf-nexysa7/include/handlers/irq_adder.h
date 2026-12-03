#ifndef HANDLERS__IRQ_ADDER_H__
#define HANDLERS__IRQ_ADDER_H__

#include <termina.h>

#include "lib/test.h"
#include "resources/counter.h"

typedef struct {
    termina__id_t _handler_id;
    struct {
        void * _that;
        void (* add)(const termina__event_t * const termina__ev,
                     void * const termina__this, const uint32_t amount);
    } counter_port;
} CIrqAdder;

Status__i32 CIrqAdder__on_irq(const termina__event_t * const termina__ev,
                              void * const termina__this,
                              const uint32_t termina__ignored__vector);

#endif
