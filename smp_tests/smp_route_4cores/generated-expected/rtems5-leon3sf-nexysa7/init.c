
#include <termina.h>

#include "app.h"
#include "lib/test.h"
#include "resources/counter.h"
#include "tasks/checker.h"
#include "tasks/raiser.h"

void termina__app__init_globals(void) {
    
    raise_timer.period.tv_sec = 0U;
    raise_timer.period.tv_usec = 20000U;
    checker_timer.period.tv_sec = 2U;
    checker_timer.period.tv_usec = 0U;
    irq_10_counter._lock_type.type = termina__resource_lock_type__none;
    irq_10_counter.value = 0U;
    irq_10_handler.core_tag = 62U;
    irq_10_handler.counter_port._that = &irq_10_counter;
    irq_10_handler.counter_port.add = &CCounter__add;
    irq_10_handler.expected_core = 3U;
    irq_11_counter._lock_type.type = termina__resource_lock_type__none;
    irq_11_counter.value = 0U;
    irq_11_handler.core_tag = 63U;
    irq_11_handler.counter_port._that = &irq_11_counter;
    irq_11_handler.counter_port.add = &CCounter__add;
    irq_11_handler.expected_core = 2U;
    irq_12_counter._lock_type.type = termina__resource_lock_type__none;
    irq_12_counter.value = 0U;
    irq_12_handler.core_tag = 64U;
    irq_12_handler.counter_port._that = &irq_12_counter;
    irq_12_handler.counter_port.add = &CCounter__add;
    irq_12_handler.expected_core = 1U;
    irq_13_counter._lock_type.type = termina__resource_lock_type__none;
    irq_13_counter.value = 0U;
    irq_13_handler.core_tag = 65U;
    irq_13_handler.counter_port._that = &irq_13_counter;
    irq_13_handler.counter_port.add = &CCounter__add;
    irq_13_handler.expected_core = 0U;
    tick_core_0_timer.period.tv_sec = 0U;
    tick_core_0_timer.period.tv_usec = 50000U;
    tick_core_0_handler.core_tag = 66U;
    tick_core_0_handler.expected_core = 0U;
    tick_core_1_timer.period.tv_sec = 0U;
    tick_core_1_timer.period.tv_usec = 50000U;
    tick_core_1_handler.core_tag = 67U;
    tick_core_1_handler.expected_core = 1U;
    tick_core_2_timer.period.tv_sec = 0U;
    tick_core_2_timer.period.tv_usec = 50000U;
    tick_core_2_handler.core_tag = 68U;
    tick_core_2_handler.expected_core = 2U;
    tick_core_3_timer.period.tv_sec = 0U;
    tick_core_3_timer.period.tv_usec = 50000U;
    tick_core_3_handler.core_tag = 69U;
    tick_core_3_handler.expected_core = 3U;
    raiser_task.rounds = 0U;
    checker_task.checked = false;
    checker_task.irq_10_port._that = &irq_10_counter;
    checker_task.irq_10_port.get = &CCounter__get;
    checker_task.irq_11_port._that = &irq_11_counter;
    checker_task.irq_11_port.get = &CCounter__get;
    checker_task.irq_12_port._that = &irq_12_counter;
    checker_task.irq_12_port.get = &CCounter__get;
    checker_task.irq_13_port._that = &irq_13_counter;
    checker_task.irq_13_port.get = &CCounter__get;

    return;

}
