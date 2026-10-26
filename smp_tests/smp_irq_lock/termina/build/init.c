
#include <termina.h>

#include "app.h"
#include "handlers/irq_adder.h"
#include "lib/test.h"
#include "resources/counter.h"
#include "tasks/adder_a.h"
#include "tasks/adder_b.h"
#include "tasks/checker.h"

void termina__app__init_globals(void) {
    
    shared_counter._lock_type.type = termina__resource_lock_type__none;
    shared_counter.value = 0U;
    adder_a_timer.period.tv_sec = 0U;
    adder_a_timer.period.tv_usec = 20000U;
    adder_b_timer.period.tv_sec = 0U;
    adder_b_timer.period.tv_usec = 20000U;
    checker_timer.period.tv_sec = 3U;
    checker_timer.period.tv_usec = 0U;
    irq10_handler.counter_port._that = &shared_counter;
    irq10_handler.counter_port.add = &CCounter__add;
    adder_a_task.counter_port._that = &shared_counter;
    adder_a_task.counter_port.add = &CCounter__add;
    adder_a_task.rounds = 0U;
    adder_a_task.system_port.clock_get_uptime = &SystemEntry__clock_get_uptime;
    adder_b_task.counter_port._that = &shared_counter;
    adder_b_task.counter_port.add = &CCounter__add;
    adder_b_task.rounds = 0U;
    adder_b_task.system_port.clock_get_uptime = &SystemEntry__clock_get_uptime;
    checker_task.checked = false;
    checker_task.counter_port._that = &shared_counter;
    checker_task.counter_port.get = &CCounter__get;

    return;

}
