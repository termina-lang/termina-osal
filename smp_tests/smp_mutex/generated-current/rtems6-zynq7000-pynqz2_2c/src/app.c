
#include "app.h"

CCounter local_res;

CCounter shared_res;

PeriodicTimer local_a_timer;

PeriodicTimer local_b_timer;

PeriodicTimer shared_a_timer;

PeriodicTimer shared_b_timer;

PeriodicTimer local_checker_timer;

PeriodicTimer shared_checker_timer;

CAdder local_a_task;

CAdder local_b_task;

CAdder shared_a_task;

CAdder shared_b_task;

CChecker local_checker_task;

CChecker shared_checker_task;
