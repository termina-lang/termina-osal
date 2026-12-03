
#include "app.h"

CSlots slots;

PeriodicTimer faulty_timer;

termina__msg_queue_t go_channel;

CToucher toucher_handler;

CFault fault_handler;

CFaulty faulty_task;

CWaiter waiter_task;
