#ifndef HANDLERS__TC_RECEIVER_H__
#define HANDLERS__TC_RECEIVER_H__

#include <termina.h>

#include "common/pus.h"
#include "lib/test.h"
#include "lib/uplink.h"

#include "option.h"
#include "status.h"

typedef struct {
    termina__id_t _handler_id;
    termina__out_port_t tc_channel_out;
    termina__allocator_t tc_pool_port;
    uint32_t next;
} CTCReceiver;

Status__i32 CTCReceiver__receive_tc(const termina__event_t * const termina__ev,
                                    void * const termina__this,
                                    const uint32_t termina__ignored__vector);

#endif
