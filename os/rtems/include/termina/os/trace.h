/**
 * @file
 * @ingroup termina__osal__os
 *
 * @brief Lock of the trace recorder.
 *
 * Each core writes in a buffer of its own, so the lock only keeps out the
 * interrupts of the current core.
 */

#ifndef TERMINA__OS__TRACE_H__
#define TERMINA__OS__TRACE_H__

#include <rtems.h>

#include <termina/types.h>

/** @brief Interrupt level saved by termina__os__trace__lock(). */
typedef rtems_interrupt_level termina__os__trace__lock_t;

/**
 * @brief Disables the interrupts of the current core.
 *
 * @return The interrupt level before the call.
 */
static inline termina__os__trace__lock_t termina__os__trace__lock(void) {

    rtems_interrupt_level level;

    rtems_interrupt_local_disable(level);

    return level;

}

/**
 * @brief Restores the interrupt level saved by termina__os__trace__lock().
 *
 * @param[in]  lock  Value returned by termina__os__trace__lock().
 */
static inline void termina__os__trace__unlock(const termina__os__trace__lock_t lock) {

    rtems_interrupt_local_enable(lock);

}

#endif // TERMINA__OS__TRACE_H__
