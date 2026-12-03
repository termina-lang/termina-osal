
#include "app.h"

CCounter core_1_counter;

CCounter core_0_counter;

PeriodicTimer raise_timer;

PeriodicTimer checker_timer;

PeriodicTimer tick_core_1_timer;

PeriodicTimer tick_core_0_timer;

CIrqCounter irq_core_1_handler;

CIrqCounter irq_core_0_handler;

CTickChecker tick_core_1_handler;

CTickChecker tick_core_0_handler;

CRaiser raiser_task;

CChecker checker_task;
