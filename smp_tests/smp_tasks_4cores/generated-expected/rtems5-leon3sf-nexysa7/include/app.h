#ifndef APP_H__
#define APP_H__

#include <termina.h>

#include "tasks/ring.h"

extern PeriodicTimer ring_timer;

extern PeriodicTimer idle_1_timer;

extern PeriodicTimer idle_3_timer;

extern termina__msg_queue_t ring_01;

extern termina__msg_queue_t ring_12;

extern termina__msg_queue_t ring_23;

extern CRingFirst ring_0;

extern CRingMiddle ring_1;

extern CRingMiddle ring_2;

extern CRingLast ring_3;

extern CIdle b_idle_1;

extern CIdle a_idle_3;

#endif
