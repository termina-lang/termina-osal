#ifndef APP_H__
#define APP_H__

#include <termina.h>

#include "handlers/irq_counter.h"
#include "handlers/tick_checker.h"
#include "resources/counter.h"
#include "tasks/checker.h"
#include "tasks/raiser.h"

extern CCounter core_1_counter;

extern CCounter core_0_counter;

extern PeriodicTimer raise_timer;

extern PeriodicTimer checker_timer;

extern PeriodicTimer tick_core_1_timer;

extern PeriodicTimer tick_core_0_timer;

extern CIrqCounter irq_core_1_handler;

extern CIrqCounter irq_core_0_handler;

extern CTickChecker tick_core_1_handler;

extern CTickChecker tick_core_0_handler;

extern CRaiser raiser_task;

extern CChecker checker_task;

#endif
