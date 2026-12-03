#ifndef APP_H__
#define APP_H__

#include <termina.h>

#include "handlers/fault.h"
#include "tasks/faulty.h"
#include "tasks/heartbeat.h"

extern PeriodicTimer faulty_timer;

extern termina__msg_queue_t go_0;

extern termina__msg_queue_t go_1;

extern termina__msg_queue_t go_3;

extern CFault fault_handler;

extern CFaulty faulty_task;

extern CHeartbeat heartbeat_0;

extern CHeartbeat heartbeat_1;

extern CHeartbeat heartbeat_3;

#endif
