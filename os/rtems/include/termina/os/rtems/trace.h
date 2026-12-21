/**
 * @file
 * @ingroup termina__osal__os
 *
 * @brief Start of the trace on RTEMS.
 */

#ifndef TERMINA__OS__RTEMS__TRACE_H__
#define TERMINA__OS__RTEMS__TRACE_H__

#include <rtems.h>

#include <termina.h>

#if defined(TERMINA__TRACE)

/** @brief Timers of RTEMS that the trace takes: the one of the UPTIME items. */
#define TERMINA__RTEMS__TRACE__TIMERS 1U

/** @brief Member of the initial extensions that records the thread switches. */
#define TERMINA__RTEMS__TRACE__EXTENSIONS .thread_switch = termina__rtems__trace__thread_switch

/**
 * @brief User extension of RTEMS that records each thread switch with the
 *        object identifier of the thread that enters.
 *
 * @param[in]  executing  Thread that leaves.
 * @param[in]  heir       Thread that enters.
 */
void termina__rtems__trace__thread_switch(rtems_tcb * const executing, rtems_tcb * const heir);

/**
 * @brief Sets up the trace and arms the timer that writes an UPTIME item at
 *        each tick.
 *
 * Called by the initialization task before the initialization of the
 * application.
 *
 * @param[out] status  termina__error__os_failure if the timer cannot be
 *                     created, termina__error__timer_arm if it cannot be
 *                     armed.
 */
void termina__rtems__trace__init(termina__error_code_t * const status);

#else

#define TERMINA__RTEMS__TRACE__TIMERS 0U

#define TERMINA__RTEMS__TRACE__EXTENSIONS

#define termina__rtems__trace__init(status) ((void)0)

#endif

#endif // TERMINA__OS__RTEMS__TRACE_H__
