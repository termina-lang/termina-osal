
#include <termina.h>

#include "app.h"
#include "lib/test.h"
#include "tasks/boot.h"

void termina__app__init_globals(void) {
    
    boot_timer.period.tv_sec = 0U;
    boot_timer.period.tv_usec = 100000U;
    boot_task.checked = false;

    return;

}
