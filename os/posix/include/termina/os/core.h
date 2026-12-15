/**
 * @file
 * @ingroup termina__osal__posix
 *
 * @brief Cores of the emulation.
 */

#ifndef TERMINA__OS__CORE_H__
#define TERMINA__OS__CORE_H__

#include <termina/types.h>

/**
 * @brief Core that runs the caller. The emulation has a single core, numbered
 *        0.
 */
static inline termina__core_t termina__os__core__current(void) {

    return 0U;

}

#endif // TERMINA__OS__CORE_H__
