
#include "app.h"

PeriodicTimer ring_timer;

PeriodicTimer idle_1_timer;

PeriodicTimer idle_3_timer;

termina__msg_queue_t ring_01;

termina__msg_queue_t ring_12;

termina__msg_queue_t ring_23;

CRingFirst ring_0;

CRingMiddle ring_1;

CRingMiddle ring_2;

CRingLast ring_3;

CIdle b_idle_1;

CIdle a_idle_3;
