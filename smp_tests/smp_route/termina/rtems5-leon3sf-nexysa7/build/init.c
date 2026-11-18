
#include <termina.h>

#include "app.h"
#include "lib/test.h"
#include "resources/counter.h"
#include "tasks/checker.h"
#include "tasks/raiser.h"

void termina__app__init_globals(void) {
    
    core_1_counter._lock_type.type = termina__resource_lock_type__none;
    core_1_counter.value = 0U;
    core_0_counter._lock_type.type = termina__resource_lock_type__none;
    core_0_counter.value = 0U;
    raise_timer.period.tv_sec = 0U;
    raise_timer.period.tv_usec = 20000U;
    checker_timer.period.tv_sec = 2U;
    checker_timer.period.tv_usec = 0U;
    tick_core_1_timer.period.tv_sec = 0U;
    tick_core_1_timer.period.tv_usec = 50000U;
    tick_core_0_timer.period.tv_sec = 0U;
    tick_core_0_timer.period.tv_usec = 50000U;
    irq_core_1_handler.core_tag = 62U;
    irq_core_1_handler.counter_port._that = &core_1_counter;
    irq_core_1_handler.counter_port.add = &CCounter__add;
    irq_core_1_handler.expected_core = 1U;
    irq_core_0_handler.core_tag = 63U;
    irq_core_0_handler.counter_port._that = &core_0_counter;
    irq_core_0_handler.counter_port.add = &CCounter__add;
    irq_core_0_handler.expected_core = 0U;
    tick_core_1_handler.core_tag = 64U;
    tick_core_1_handler.expected_core = 1U;
    tick_core_0_handler.core_tag = 65U;
    tick_core_0_handler.expected_core = 0U;
    raiser_task.rounds = 0U;
    checker_task.checked = false;
    checker_task.core_0_port._that = &core_0_counter;
    checker_task.core_0_port.get = &CCounter__get;
    checker_task.core_1_port._that = &core_1_counter;
    checker_task.core_1_port.get = &CCounter__get;

    return;

}
