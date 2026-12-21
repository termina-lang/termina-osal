/**
 * @file
 * @ingroup termina__osal__os
 *
 * @brief Start of the trace on RTEMS, the timer that writes the UPTIME items
 *        and the extension that records the thread switches.
 */

#include <rtems.h>
#include <rtems/score/thread.h>

#include "config.h"

#include <termina.h>
#include <termina/os/rtems/trace.h>

// Timer that writes an UPTIME item at each tick.
static rtems_id termina__rtems__trace__timer_id;

// Runs inside the clock interrupt, writes the UPTIME item and arms the timer
// for the next tick.
static void termina__rtems__trace__tick(rtems_id timer_id, void * arg) {

    (void)arg;

    termina__trace__irq_entry(TERMINA__TRACE__IRQ__CLOCK);

    termina__trace__uptime();

    if (rtems_timer_fire_after(timer_id, 1U, termina__rtems__trace__tick, NULL) != RTEMS_SUCCESSFUL) {
        termina__except__runtime_failure(0U, termina__runtime_operation__timer_arm,
                                         termina__error__timer_arm);
    }

    termina__trace__irq_exit(TERMINA__TRACE__IRQ__CLOCK);

    return;

}

void termina__rtems__trace__thread_switch(rtems_tcb * const executing, rtems_tcb * const heir) {

    (void)executing;

    termina__shared__trace__produce(TERMINA__TRACE__KIND__THREAD_SWITCH, heir->Object.id);

    return;

}

void termina__rtems__trace__init(termina__error_code_t * const status) {

    *status = termina__error__none;

    termina__trace__init();

    if (rtems_timer_create(rtems_build_name('T', 'R', 'C', 'E'),
                           &termina__rtems__trace__timer_id) != RTEMS_SUCCESSFUL) {

        *status = termina__error__os_failure;

    } else if (rtems_timer_fire_after(termina__rtems__trace__timer_id, 1U,
                                      termina__rtems__trace__tick, NULL) != RTEMS_SUCCESSFUL) {

        *status = termina__error__timer_arm;

    }

    return;

}
