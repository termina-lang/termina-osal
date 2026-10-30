
#include <termina.h>

#include "app.h"
#include "lib/test.h"
#include "tasks/bench.h"

void termina__app__init_globals(void) {
    
    res_0._lock_type.type = termina__resource_lock_type__none;
    res_0.value = 0U;
    res_1._lock_type.type = termina__resource_lock_type__none;
    res_1.value = 0U;
    user_0_timer.period.tv_sec = 0U;
    user_0_timer.period.tv_usec = 50000U;
    user_1_timer.period.tv_sec = 0U;
    user_1_timer.period.tv_usec = 50000U;
    bench_0_timer.period.tv_sec = 1U;
    bench_0_timer.period.tv_usec = 0U;
    bench_1_timer.period.tv_sec = 1U;
    bench_1_timer.period.tv_usec = 0U;
    user_0_task.core = 0U;
    user_0_task.tag = 40U;
    user_0_task.value_port._that = &res_0;
    user_0_task.value_port.get = &CValue__get;
    user_1_task.core = 1U;
    user_1_task.tag = 41U;
    user_1_task.value_port._that = &res_1;
    user_1_task.value_port.get = &CValue__get;
    bench_0_task.ceiling = 10U;
    bench_0_task.core = 0U;
    bench_0_task.done = false;
    bench_0_task.done_id = 1U;
    bench_0_task.mutex_id = 0U;
    bench_0_task.tag_bench = 43U;
    bench_0_task.tag_core = 42U;
    bench_0_task.value_port._that = &res_0;
    bench_0_task.value_port.get = &CValue__get;
    bench_1_task.ceiling = 11U;
    bench_1_task.core = 1U;
    bench_1_task.done = false;
    bench_1_task.done_id = 2U;
    bench_1_task.mutex_id = 1U;
    bench_1_task.tag_bench = 45U;
    bench_1_task.tag_core = 44U;
    bench_1_task.value_port._that = &res_1;
    bench_1_task.value_port.get = &CValue__get;

    return;

}
