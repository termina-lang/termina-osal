#ifndef LIB__ACCEPT_H__
#define LIB__ACCEPT_H__

#include <termina.h>

#include "common/pus.h"

#include "option.h"
#include "status.h"

Status__u32 accept_tc(const TCDescriptor * const tc);

TMDescriptor verification_tm(const uint32_t subtype, const uint32_t seq,
                             const uint32_t code);

#endif
