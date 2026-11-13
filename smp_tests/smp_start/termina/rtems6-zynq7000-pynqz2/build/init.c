
#include <termina.h>

#include "app.h"
#include "lib/test.h"

void termina__app__init_globals(void) {
    
    a_timer.period.tv_sec = 1U;
    a_timer.period.tv_usec = 0U;
    b_timer.period.tv_sec = 1U;
    b_timer.period.tv_usec = 0U;
    c_timer.period.tv_sec = 1U;
    c_timer.period.tv_usec = 0U;
    d_timer.period.tv_sec = 1U;
    d_timer.period.tv_usec = 0U;
    a_low.ticks = 0U;
    b_high.ticks = 0U;
    c_low.ticks = 0U;
    d_high.ticks = 0U;

    return;

}
