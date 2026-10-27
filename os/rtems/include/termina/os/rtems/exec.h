#ifndef TERMINA__OS__RTEMS__EXEC_H__
#define TERMINA__OS__RTEMS__EXEC_H__

#include <termina.h>

#include <rtems.h>

#if defined(RTEMS_SMP)

/**
 * \brief Parks the calling core for good: interrupts disabled and an endless
 *        loop, after telling termina__os__exec__quiesce that it has stopped.
 *
 * Called by the cores that the quiesce of another core shuts down (from the
 * fatal extension), and by a core that raises an exception while another core
 * is already handling one.
 */
_Noreturn void termina__rtems__exec__park(void);

#endif

#endif // TERMINA__OS__RTEMS__EXEC_H__
