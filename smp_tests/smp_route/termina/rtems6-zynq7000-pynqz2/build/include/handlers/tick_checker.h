#ifndef HANDLERS__TICK_CHECKER_H__
#define HANDLERS__TICK_CHECKER_H__

#include <termina.h>

#include "lib/test.h"

typedef struct {
    termina__id_t _handler_id;
    uint32_t core_tag;
    uint32_t expected_core;
} CTickChecker;

Status__i32 CTickChecker__on_tick(const termina__event_t * const termina__ev,
                                  void * const termina__this,
                                  const TimeVal termina__ignored__now);

#endif
