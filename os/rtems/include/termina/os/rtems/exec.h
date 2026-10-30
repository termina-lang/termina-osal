#ifndef TERMINA__OS__RTEMS__EXEC_H__
#define TERMINA__OS__RTEMS__EXEC_H__

#include <termina.h>

#include <rtems.h>

#if defined(RTEMS_SMP)

/**
 * \brief Tells termina__os__exec__quiesce that the calling core has stopped
 *        running the application, with its interrupts disabled for good.
 *
 * Called from the fatal extension by the cores that the quiesce of another core
 * shuts down: the BSP stops them afterwards, as for any shutdown of RTEMS.
 */
void termina__rtems__exec__mark_parked(void);

/**
 * \brief Parks the calling core for good: termina__rtems__exec__mark_parked
 *        and an endless loop.
 *
 * Called by a core that raises an exception while another core is already
 * handling one.
 */
_Noreturn void termina__rtems__exec__park(void);

#endif

#endif // TERMINA__OS__RTEMS__EXEC_H__
