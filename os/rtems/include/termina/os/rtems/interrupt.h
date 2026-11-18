#ifndef TERMINA__OS__RTEMS__INTERRUPT_H__
#define TERMINA__OS__RTEMS__INTERRUPT_H__

#include <termina.h>

#include <rtems.h>

#if defined(RTEMS_SMP)

/**
 * \brief Routes an interrupt vector to one core: from then on only that core
 *        takes it. Each platform implements it in
 *        platform/<board>/src/interrupt.c, and termina__interrupt_os__init
 *        calls it right after installing the handler, which enables the
 *        vector on the boot core.
 *
 * Some vectors pass the checks but cannot be routed, and must not be used:
 * on LEON3, line 15 (not maskable, so it reaches every core) and the
 * inter-processor interrupt of RTEMS (14 by default; masking it on the other
 * cores breaks SMP).
 *
 * @param[in]  vector  the interrupt vector, with its handler installed.
 * @param[in]  core    the core, below TERMINA__APP_CONFIG__CORES.
 * @param[out] status  termina__error__invalid_id if the vector is out of the
 *                     range of the board support package or the core does not
 *                     exist; termina__error__os_failure if RTEMS refuses or
 *                     routes it elsewhere; termina__error__none otherwise.
 */
void termina__rtems__platform__interrupt_set_core(const rtems_vector_number vector,
                                                  const termina__core_t core,
                                                  termina__error_code_t * const status);

#endif

#endif // TERMINA__OS__RTEMS__INTERRUPT_H__
