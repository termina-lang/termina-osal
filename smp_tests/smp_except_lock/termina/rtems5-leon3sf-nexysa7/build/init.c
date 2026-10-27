
#include <termina.h>

#include "app.h"
#include "handlers/fault.h"
#include "lib/test.h"
#include "tasks/faulty.h"
#include "tasks/waiter.h"

void termina__app__init_globals(void) {
    
    slots._lock_type.type = termina__resource_lock_type__none;
    for (size_t termina__i0 = 0U;
         termina__i0 < 4U;
         termina__i0 = termina__i0 + 1U) {
        slots.values[termina__i0] = 0U;
    }
    faulty_timer.period.tv_sec = 0U;
    faulty_timer.period.tv_usec = 20000U;
    toucher_handler.slots_port._that = &slots;
    toucher_handler.slots_port.touch = &CSlots__touch;
    fault_handler.count = 0U;
    faulty_task.go_out = &go_channel;
    faulty_task.rounds = 0U;
    faulty_task.slots_port._that = &slots;
    faulty_task.slots_port.touch = &CSlots__touch;
    waiter_task.slots_port._that = &slots;
    waiter_task.slots_port.touch = &CSlots__touch;
    waiter_task.steps = 0U;

    return;

}
