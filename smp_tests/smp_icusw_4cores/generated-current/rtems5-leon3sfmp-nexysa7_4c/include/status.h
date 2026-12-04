#ifndef STATUS_H__
#define STATUS_H__

#include <termina.h>

typedef struct {
    uint32_t _0;
} termina__enum__Status__u32__Failure_params_t;

typedef struct {
    termina__enum__Status__u32__Failure_params_t Failure;
    termina__enum__Status_t _variant;
} Status__u32;

#endif
