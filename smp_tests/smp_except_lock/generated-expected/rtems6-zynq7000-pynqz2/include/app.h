#ifndef APP_H__
#define APP_H__

#include <termina.h>

#include "handlers/fault.h"
#include "handlers/toucher.h"
#include "resources/slots.h"
#include "tasks/faulty.h"
#include "tasks/waiter.h"

extern CSlots slots;

extern PeriodicTimer faulty_timer;

extern termina__msg_queue_t go_channel;

extern CToucher toucher_handler;

extern CFault fault_handler;

extern CFaulty faulty_task;

extern CWaiter waiter_task;

#endif
