/**
 * @file
 * @ingroup termina__osal__os
 *
 * @brief Start of the trace on RTEMS.
 */

#ifndef TERMINA__OS__RTEMS__TRACE_H__
#define TERMINA__OS__RTEMS__TRACE_H__

#include <termina.h>

/**
 * @brief Sets up the trace, writes its first UPTIME item and arms the timer
 *        that writes one at each tick.
 *
 * Called by the initialization task before the initialization of the
 * application.
 *
 * @param[out] status  termina__error__os_failure if the timer cannot be
 *                     created, termina__error__timer_arm if it cannot be
 *                     armed.
 */
void termina__rtems__trace__init(termina__error_code_t * const status);

#endif // TERMINA__OS__RTEMS__TRACE_H__
