/**
 * @file
 * @ingroup termina__osal__os
 *
 * @brief Cores of RTEMS.
 */

#ifndef TERMINA__OS__CORE_H__
#define TERMINA__OS__CORE_H__

#include <rtems.h>

#include <termina/types.h>

/**
 * @brief Core that runs the caller.
 */
static inline termina__core_t termina__os__core__current(void) {

    return (termina__core_t)rtems_scheduler_get_processor();

}

#endif // TERMINA__OS__CORE_H__
