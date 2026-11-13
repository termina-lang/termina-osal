
#include "hal.h"
#include "FreeRTOS.h"
#include "task.h"

#include <termina.h>

extern void xPortSysTickHandler(void);

int main(void)
{
    termina__error_code_t status = termina__error__none;

    termina__hal__init();
    termina__hal__system_clock_config();

    termina__app__init(&status);

    // Starts the scheduler: it only returns if the tasks could not start
    if (termina__error__none == status) {

        termina__app__start(&status);

    }

    (void)status;

    // The initialization or the start failed
    termina__exec__reboot();
}

void termina__hal__systick_handler(void)
{
    xPortSysTickHandler();
}