#ifndef APP_H__
#define APP_H__

#include <termina.h>

#include "resources/value.h"
#include "tasks/bench.h"
#include "tasks/user.h"

extern CValue res_0;

extern CValue res_1;

extern PeriodicTimer user_0_timer;

extern PeriodicTimer user_1_timer;

extern PeriodicTimer bench_0_timer;

extern PeriodicTimer bench_1_timer;

extern CUser user_0_task;

extern CUser user_1_task;

extern CBench bench_0_task;

extern CBench bench_1_task;

#endif
