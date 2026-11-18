#ifndef HANDLERS__IRQ_COUNTER_H__
#define HANDLERS__IRQ_COUNTER_H__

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
    uint32_t core_tag;
    uint32_t expected_core;
} CIrqCounter;

Status__i32 CIrqCounter__on_irq(const termina__event_t * const termina__ev,
                                void * const termina__this,
                                const uint32_t termina__ignored__vector);

#endif
