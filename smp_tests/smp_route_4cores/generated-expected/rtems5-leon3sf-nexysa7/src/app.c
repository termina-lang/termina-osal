
#include "app.h"

PeriodicTimer raise_timer;

PeriodicTimer checker_timer;

CCounter irq_10_counter;

CIrqCounter irq_10_handler;

CCounter irq_11_counter;

CIrqCounter irq_11_handler;

CCounter irq_12_counter;

CIrqCounter irq_12_handler;

CCounter irq_13_counter;

CIrqCounter irq_13_handler;

PeriodicTimer tick_core_0_timer;

CTickChecker tick_core_0_handler;

PeriodicTimer tick_core_1_timer;

CTickChecker tick_core_1_handler;

PeriodicTimer tick_core_2_timer;

CTickChecker tick_core_2_handler;

PeriodicTimer tick_core_3_timer;

CTickChecker tick_core_3_handler;

CRaiser raiser_task;

CChecker checker_task;
