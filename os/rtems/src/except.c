#include <termina.h>
#include <termina/shared/except.h>
#include <termina/shared/exec.h>
#include <termina/os/rtems/except.h>
#include <termina/os/rtems/exec.h>
#include <termina/os/rtems/task.h>

#include <rtems.h>

#include <stdint.h>

#if defined(RTEMS_SMP)
#include <rtems/score/smpimpl.h>
#endif

//! Set by termina__rtems__except__set_ending_flag, never cleared
static _Bool termina__rtems__except__ending = false;

//! True once the cause below is known: the first one is the one reported
static _Bool termina__rtems__except__cause_set = false;

//! What the last rtems_fatal reports
static rtems_fatal_source termina__rtems__except__source = RTEMS_FATAL_SOURCE_APPLICATION;
static rtems_fatal_code termina__rtems__except__code = 0U;

static void termina__rtems__except__save_cause(const rtems_fatal_source source,
                                               const rtems_fatal_code code) {

    if (!termina__rtems__except__cause_set) {

        termina__rtems__except__cause_set = true;
        termina__rtems__except__source = source;
        termina__rtems__except__code = code;

    }

}

void termina__os__except__init_emitter(void) {

    // Nothing to do for RTEMS
    return;

}

void termina__os__except__set_cause(const termina__enum__Exception_t variant) {

    termina__rtems__except__save_cause(RTEMS_FATAL_SOURCE_APPLICATION,
                                       (rtems_fatal_code)variant + 1U);

}

void termina__rtems__except__set_ending_flag(void) {

    termina__rtems__except__ending = true;

}

_Noreturn void termina__rtems__except__call_rtems_fatal(void) {

    rtems_fatal(termina__rtems__except__source, termina__rtems__except__code);

}

void termina__rtems__except__stack_overflow(const Thread_Control * running,
                                            bool pattern_ok) {

    (void)pattern_ok;

    termina__except__stack_overflow(
        termina__rtems__task__find_task(running->Object.id));

}

void termina__rtems__except__fatal_extension(
    const rtems_fatal_source source,
    const bool always_set_to_false,
    const rtems_fatal_code code) {

    (void)always_set_to_false;

#if defined(RTEMS_SMP)
    // The quiesce of another core shuts this one down: it is not a failure of
    // its own, so the BSP stops it as in any shutdown
    if ((RTEMS_FATAL_SOURCE_SMP == source)
        && (SMP_FATAL_SHUTDOWN_RESPONSE == code)) {
        termina__rtems__exec__mark_parked();
        return;
    }
#endif

    // The last fatal error, or a shutdown: left to the extensions that follow
    if ((!termina__rtems__except__ending)
        && (RTEMS_FATAL_SOURCE_EXIT != source)) {

        // Before the cause is saved: a core that fails while another one is
        // ending the system parks here
        termina__os__exec__quiesce();

        termina__rtems__except__save_cause(source, code);

        if (RTEMS_FATAL_SOURCE_EXCEPTION == source) {

            termina__rtems__platform__processor_fault(
                (const CPU_Exception_frame *)code);

        } else {

            termina__except__kernel_failure((uint32_t)source, (size_t)code);

        }

    }

}
