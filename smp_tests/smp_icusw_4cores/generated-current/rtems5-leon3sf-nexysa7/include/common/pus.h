#ifndef COMMON__PUS_H__
#define COMMON__PUS_H__

#include <termina.h>

#include "option.h"
#include "status.h"

typedef struct {
    uint32_t apid;
    uint32_t seq;
    uint32_t service;
    uint32_t subtype;
    size_t data_len;
    uint32_t data[4U];
} TCDescriptor;

typedef struct {
    uint32_t service;
    uint32_t subtype;
    size_t data_len;
    uint32_t data[12U];
} TMDescriptor;

#endif
