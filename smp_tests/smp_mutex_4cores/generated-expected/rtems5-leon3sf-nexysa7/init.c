
#include <termina.h>

#include "app.h"
#include "lib/test.h"
#include "resources/counter.h"
#include "tasks/adder.h"

void termina__app__init_globals(void) {
    
    shared_res._lock_type.type = termina__resource_lock_type__none;
    shared_res.value = 0U;
    local_res._lock_type.type = termina__resource_lock_type__none;
    local_res.value = 0U;
    shared_a_timer.period.tv_sec = 0U;
    shared_a_timer.period.tv_usec = 200000U;
    shared_b_timer.period.tv_sec = 0U;
    shared_b_timer.period.tv_usec = 200000U;
    shared_c_timer.period.tv_sec = 0U;
    shared_c_timer.period.tv_usec = 200000U;
    local_a_timer.period.tv_sec = 0U;
    local_a_timer.period.tv_usec = 200000U;
    local_b_timer.period.tv_sec = 0U;
    local_b_timer.period.tv_usec = 200000U;
    shared_checker_timer.period.tv_sec = 8U;
    shared_checker_timer.period.tv_usec = 0U;
    local_checker_timer.period.tv_sec = 8U;
    local_checker_timer.period.tv_usec = 0U;
    shared_a_task.core = 0U;
    shared_a_task.counter_port._that = &shared_res;
    shared_a_task.counter_port.add = &CCounter__add;
    shared_a_task.done_id = 1U;
    shared_a_task.rounds = 0U;
    shared_a_task.tag = 30U;
    shared_b_task.core = 1U;
    shared_b_task.counter_port._that = &shared_res;
    shared_b_task.counter_port.add = &CCounter__add;
    shared_b_task.done_id = 2U;
    shared_b_task.rounds = 0U;
    shared_b_task.tag = 31U;
    shared_c_task.core = 2U;
    shared_c_task.counter_port._that = &shared_res;
    shared_c_task.counter_port.add = &CCounter__add;
    shared_c_task.done_id = 3U;
    shared_c_task.rounds = 0U;
    shared_c_task.tag = 32U;
    local_a_task.core = 3U;
    local_a_task.counter_port._that = &local_res;
    local_a_task.counter_port.add = &CCounter__add;
    local_a_task.done_id = 4U;
    local_a_task.rounds = 0U;
    local_a_task.tag = 33U;
    local_b_task.core = 3U;
    local_b_task.counter_port._that = &local_res;
    local_b_task.counter_port.add = &CCounter__add;
    local_b_task.done_id = 5U;
    local_b_task.rounds = 0U;
    local_b_task.tag = 34U;
    local_checker_task.adders = 2U;
    local_checker_task.checked = false;
    local_checker_task.core = 3U;
    local_checker_task.counter_port._that = &local_res;
    local_checker_task.counter_port.get = &CCounter__get;
    local_checker_task.done_id = 6U;
    local_checker_task.tag_core = 35U;
    local_checker_task.tag_total = 36U;
    shared_checker_task.adders = 3U;
    shared_checker_task.checked = false;
    shared_checker_task.core = 3U;
    shared_checker_task.counter_port._that = &shared_res;
    shared_checker_task.counter_port.get = &CCounter__get;
    shared_checker_task.done_id = 7U;
    shared_checker_task.tag_core = 37U;
    shared_checker_task.tag_total = 38U;

    return;

}
