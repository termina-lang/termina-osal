#include <termina.h>
#include <termina/os/rtems/except.h>

_Noreturn void termina__exec__reboot(void) {

    termina__rtems__except__set_ending_flag();

#ifdef TERMINA__PROFILE__DEBUG
    // Stops under gdb with the stack that led here still in place
    __asm__ __volatile__ ("ta 1");
#endif

    // RTEMS finishes: the BSP prints the cause and the processor halts with
    // the fatal source and code in g2 and g3
    termina__rtems__except__call_rtems_fatal();

}
