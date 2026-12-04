#ifndef APP_H__
#define APP_H__

#include <termina.h>

#include "handlers/fault.h"
#include "tasks/faulty.h"
#include "tasks/heartbeat.h"

extern PeriodicTimer faulty_timer;

extern termina__msg_queue_t go_channel;

extern CFault fault_handler;

extern CFaulty faulty_task;

extern CHeartbeat heartbeat_task;

#endif
