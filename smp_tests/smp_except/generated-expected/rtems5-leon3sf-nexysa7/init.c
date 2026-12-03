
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
    faulty_task.go_out = &go_channel;
    faulty_task.rounds = 0U;
    for (size_t termina__i0 = 0U;
         termina__i0 < 4U;
         termina__i0 = termina__i0 + 1U) {
        faulty_task.values[termina__i0] = 0U;
    }
    heartbeat_task.steps = 0U;

    return;

}
