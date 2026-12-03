
#include <termina.h>

#include "app.h"
#include "handlers/fault.h"
#include "lib/test.h"
#include "tasks/faulty.h"
#include "tasks/heartbeat.h"

void termina__app__init_globals(void) {
    
    faulty_timer.period.tv_sec = 0U;
    faulty_timer.period.tv_usec = 20000U;
    fault_handler.count = 0U;
    faulty_task.go_0_out = &go_0;
    faulty_task.go_1_out = &go_1;
    faulty_task.go_3_out = &go_3;
    faulty_task.rounds = 0U;
    for (size_t termina__i0 = 0U;
         termina__i0 < 4U;
         termina__i0 = termina__i0 + 1U) {
        faulty_task.values[termina__i0] = 0U;
    }
    heartbeat_0.core = 0U;
    heartbeat_0.steps = 0U;
    heartbeat_0.tag = 51U;
    heartbeat_1.core = 1U;
    heartbeat_1.steps = 0U;
    heartbeat_1.tag = 52U;
    heartbeat_3.core = 3U;
    heartbeat_3.steps = 0U;
    heartbeat_3.tag = 53U;

    return;

}
