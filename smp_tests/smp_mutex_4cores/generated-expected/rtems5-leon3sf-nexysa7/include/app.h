#ifndef APP_H__
#define APP_H__

#include <termina.h>

#include "resources/counter.h"
#include "tasks/adder.h"
#include "tasks/checker.h"

extern CCounter shared_res;

extern CCounter local_res;

extern PeriodicTimer shared_a_timer;

extern PeriodicTimer shared_b_timer;

extern PeriodicTimer shared_c_timer;

extern PeriodicTimer local_a_timer;

extern PeriodicTimer local_b_timer;

extern PeriodicTimer shared_checker_timer;

extern PeriodicTimer local_checker_timer;

extern CAdder shared_a_task;

extern CAdder shared_b_task;

extern CAdder shared_c_task;

extern CAdder local_a_task;

extern CAdder local_b_task;

extern CChecker local_checker_task;

extern CChecker shared_checker_task;

#endif
