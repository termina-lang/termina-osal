
#include "app.h"

PeriodicTimer faulty_timer;

termina__msg_queue_t go_channel;

CFault fault_handler;

CFaulty faulty_task;

CHeartbeat heartbeat_task;
