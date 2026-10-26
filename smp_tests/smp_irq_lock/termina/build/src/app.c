
#include "app.h"

CCounter shared_counter;

PeriodicTimer adder_a_timer;

PeriodicTimer adder_b_timer;

PeriodicTimer checker_timer;

CIrqAdder irq10_handler;

CAdderA adder_a_task;

CAdderB adder_b_task;

CChecker checker_task;
