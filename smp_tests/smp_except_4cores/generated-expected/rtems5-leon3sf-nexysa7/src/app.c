
#include "app.h"

PeriodicTimer faulty_timer;

termina__msg_queue_t go_0;

termina__msg_queue_t go_1;

termina__msg_queue_t go_3;

CFault fault_handler;

CFaulty faulty_task;

CHeartbeat heartbeat_0;

CHeartbeat heartbeat_1;

CHeartbeat heartbeat_3;
