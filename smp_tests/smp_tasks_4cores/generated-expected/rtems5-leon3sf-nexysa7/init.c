
#include <termina.h>

#include "app.h"
#include "lib/test.h"
#include "tasks/ring.h"

void termina__app__init_globals(void) {
    
    ring_timer.period.tv_sec = 0U;
    ring_timer.period.tv_usec = 200000U;
    idle_1_timer.period.tv_sec = 1U;
    idle_1_timer.period.tv_usec = 0U;
    idle_3_timer.period.tv_sec = 1U;
    idle_3_timer.period.tv_usec = 0U;
    ring_0.core = 0U;
    ring_0.count = 0U;
    ring_0.next_out = &ring_01;
    ring_0.tag = 1U;
    ring_1.core = 1U;
    ring_1.next_out = &ring_12;
    ring_1.tag = 2U;
    ring_2.core = 2U;
    ring_2.next_out = &ring_23;
    ring_2.tag = 3U;
    ring_3.core = 3U;
    ring_3.expected = 0U;
    ring_3.tag = 4U;
    b_idle_1.ticks = 0U;
    a_idle_3.ticks = 0U;

    return;

}
