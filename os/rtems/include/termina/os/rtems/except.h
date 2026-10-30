#ifndef TERMINA__OS__RTEMS__EXCEPT_H__
#define TERMINA__OS__RTEMS__EXCEPT_H__

#include <termina.h>

#include <rtems.h>
#include <rtems/score/thread.h>

/**
 * \brief Raises EProcessorFault from the exception frame that RTEMS passes
 *        with a fatal error of source RTEMS_FATAL_SOURCE_EXCEPTION.
 *
 * The frame belongs to the CPU port of RTEMS, so each platform implements it.
 *
 * @param[in] frame  The exception frame.
 */
_Noreturn void termina__rtems__platform__processor_fault(
    const CPU_Exception_frame * const frame);

/**
 * \brief Reporter of the stack checker of RTEMS, which raises EStackOverflow
 *        with the task whose stack overflowed.
 */
void termina__rtems__except__stack_overflow(const Thread_Control * running,
                                            bool pattern_ok);

/**
 * \brief Sets the flag that makes the fatal extension return at once, so that
 *        the fatal errors from here on go straight to the BSP.
 *
 * termina__exec__reboot calls it before its debug stop, which is itself a
 * fatal error when no debugger catches it.
 */
void termina__rtems__except__set_ending_flag(void);

/**
 * \brief Calls rtems_fatal with the cause of the end of the system, so that
 *        RTEMS finishes as it would without Termina: the source and code of
 *        the fatal error that RTEMS reported or, for an exception of Termina,
 *        RTEMS_FATAL_SOURCE_APPLICATION and the variant of the exception plus
 *        one. Code 0 is an end with no exception, a failed initialization.
 */
_Noreturn void termina__rtems__except__call_rtems_fatal(void);

/**
 * \brief Fatal extension of RTEMS, registered as an initial extension.
 */
void termina__rtems__except__fatal_extension(rtems_fatal_source source,
                                             bool always_set_to_false,
                                             rtems_fatal_code code);

#endif // TERMINA__OS__RTEMS__EXCEPT_H__
