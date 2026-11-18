#ifndef APP_H__
#define APP_H__

#include <termina.h>

#include "handlers/irq_counter.h"
#include "handlers/tick_checker.h"
#include "resources/counter.h"
#include "tasks/checker.h"
#include "tasks/raiser.h"

extern PeriodicTimer raise_timer;

extern PeriodicTimer checker_timer;

extern CCounter irq_10_counter;

extern CIrqCounter irq_10_handler;

extern CCounter irq_11_counter;

extern CIrqCounter irq_11_handler;

extern CCounter irq_12_counter;

extern CIrqCounter irq_12_handler;

extern CCounter irq_13_counter;

extern CIrqCounter irq_13_handler;

extern PeriodicTimer tick_core_0_timer;

extern CTickChecker tick_core_0_handler;

extern PeriodicTimer tick_core_1_timer;

extern CTickChecker tick_core_1_handler;

extern PeriodicTimer tick_core_2_timer;

extern CTickChecker tick_core_2_handler;

extern PeriodicTimer tick_core_3_timer;

extern CTickChecker tick_core_3_handler;

extern CRaiser raiser_task;

extern CChecker checker_task;

#endif
