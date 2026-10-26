#ifndef APP_H__
#define APP_H__

#include <termina.h>

#include "handlers/irq_adder.h"
#include "resources/counter.h"
#include "tasks/adder_a.h"
#include "tasks/adder_b.h"
#include "tasks/checker.h"

extern CCounter shared_counter;

extern PeriodicTimer adder_a_timer;

extern PeriodicTimer adder_b_timer;

extern PeriodicTimer checker_timer;

extern CIrqAdder irq10_handler;

extern CAdderA adder_a_task;

extern CAdderB adder_b_task;

extern CChecker checker_task;

#endif
