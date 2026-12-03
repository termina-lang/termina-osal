
#include <termina.h>

#include "app.h"
#include "lib/test.h"
#include "resources/counter.h"
#include "tasks/adder.h"
#include "tasks/checker.h"

void termina__app__init_globals(void) {
    
    local_res._lock_type.type = termina__resource_lock_type__none;
    local_res.value = 0U;
    shared_res._lock_type.type = termina__resource_lock_type__none;
    shared_res.value = 0U;
    local_a_timer.period.tv_sec = 0U;
    local_a_timer.period.tv_usec = 50000U;
    local_b_timer.period.tv_sec = 0U;
    local_b_timer.period.tv_usec = 50000U;
    shared_a_timer.period.tv_sec = 0U;
    shared_a_timer.period.tv_usec = 50000U;
    shared_b_timer.period.tv_sec = 0U;
    shared_b_timer.period.tv_usec = 50000U;
    local_checker_timer.period.tv_sec = 3U;
    local_checker_timer.period.tv_usec = 0U;
    shared_checker_timer.period.tv_sec = 3U;
    shared_checker_timer.period.tv_usec = 0U;
    local_a_task.core = 1U;
    local_a_task.counter_port._that = &local_res;
    local_a_task.counter_port.add = &CCounter__add;
    local_a_task.done_id = 1U;
    local_a_task.rounds = 0U;
    local_a_task.tag = 30U;
    local_b_task.core = 1U;
    local_b_task.counter_port._that = &local_res;
    local_b_task.counter_port.add = &CCounter__add;
    local_b_task.done_id = 2U;
    local_b_task.rounds = 0U;
    local_b_task.tag = 31U;
    shared_a_task.core = 0U;
    shared_a_task.counter_port._that = &shared_res;
    shared_a_task.counter_port.add = &CCounter__add;
    shared_a_task.done_id = 3U;
    shared_a_task.rounds = 0U;
    shared_a_task.tag = 32U;
    shared_b_task.core = 1U;
    shared_b_task.counter_port._that = &shared_res;
    shared_b_task.counter_port.add = &CCounter__add;
    shared_b_task.done_id = 4U;
    shared_b_task.rounds = 0U;
    shared_b_task.tag = 33U;
    local_checker_task.checked = false;
    local_checker_task.core = 1U;
    local_checker_task.counter_port._that = &local_res;
    local_checker_task.counter_port.get = &CCounter__get;
    local_checker_task.done_id = 5U;
    local_checker_task.tag_core = 34U;
    local_checker_task.tag_total = 35U;
    shared_checker_task.checked = false;
    shared_checker_task.core = 0U;
    shared_checker_task.counter_port._that = &shared_res;
    shared_checker_task.counter_port.get = &CCounter__get;
    shared_checker_task.done_id = 6U;
    shared_checker_task.tag_core = 36U;
    shared_checker_task.tag_total = 37U;

    return;

}
