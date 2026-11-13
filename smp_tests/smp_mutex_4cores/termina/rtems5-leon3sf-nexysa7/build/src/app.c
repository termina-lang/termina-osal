
#include "app.h"

CCounter shared_res;

CCounter local_res;

PeriodicTimer shared_a_timer;

PeriodicTimer shared_b_timer;

PeriodicTimer shared_c_timer;

PeriodicTimer local_a_timer;

PeriodicTimer local_b_timer;

PeriodicTimer shared_checker_timer;

PeriodicTimer local_checker_timer;

CAdder shared_a_task;

CAdder shared_b_task;

CAdder shared_c_task;

CAdder local_a_task;

CAdder local_b_task;

CChecker local_checker_task;

CChecker shared_checker_task;
