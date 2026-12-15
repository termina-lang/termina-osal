/**
 * @file
 * @ingroup termina__osal__posix
 *
 * @brief Lock of the trace recorder.
 *
 * Each core writes in a buffer of its own, so the lock only keeps out the
 * interrupts of the current core. The emulation models the interrupts with
 * signals, and the lock blocks them.
 */

#ifndef TERMINA__OS__TRACE_H__
#define TERMINA__OS__TRACE_H__

#include <termina/types.h>

/** @brief State saved by termina__os__trace__lock(). */
typedef uint32_t termina__os__trace__lock_t;

void termina__posix__signal__disable(void);
void termina__posix__signal__enable(void);

/**
 * @brief Blocks the signals that model the interrupts.
 *
 * @return 0. The emulation keeps the nesting level of the blocked signals, so
 *         termina__os__trace__unlock() needs no saved state.
 */
static inline termina__os__trace__lock_t termina__os__trace__lock(void) {

    termina__posix__signal__disable();

    return 0U;

}

/**
 * @brief Unblocks the signals blocked by termina__os__trace__lock().
 *
 * @param[in]  lock  Value returned by termina__os__trace__lock().
 */
static inline void termina__os__trace__unlock(const termina__os__trace__lock_t lock) {

    (void)lock;

    termina__posix__signal__enable();

}

#endif // TERMINA__OS__TRACE_H__
