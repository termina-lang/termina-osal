#ifndef LIB__UPLINK_H__
#define LIB__UPLINK_H__

#include <termina.h>

#include "common/pus.h"

#include "option.h"
#include "status.h"

uint32_t uplink_time(const uint32_t number);

void uplink_tc(const uint32_t number, TCDescriptor * const tc);

uint32_t expected_acceptance(const uint32_t seq);

uint32_t expected_execution(const uint32_t seq);

#endif
