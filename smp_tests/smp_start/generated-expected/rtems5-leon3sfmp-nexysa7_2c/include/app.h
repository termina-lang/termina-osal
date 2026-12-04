#ifndef APP_H__
#define APP_H__

#include <termina.h>

#include "tasks/worker.h"

extern PeriodicTimer a_timer;

extern PeriodicTimer b_timer;

extern PeriodicTimer c_timer;

extern PeriodicTimer d_timer;

extern CWorker a_low;

extern CWorker b_high;

extern CWorker c_low;

extern CWorker d_high;

#endif
