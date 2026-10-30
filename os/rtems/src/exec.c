#include <termina.h>
#include <termina/shared/exec.h>
#include <termina/os/rtems/exec.h>

#include <rtems.h>

#if defined(RTEMS_SMP)

#include <rtems/counter.h>
#include <rtems/score/smpimpl.h>

#include <stdatomic.h>

/**
 * \brief How long the quiesce waits for the other cores to park: longer than
 *        any core may run with interrupts disabled. A core still missing
 *        after it can only be spinning on an irq lock that the quiescing core
 *        holds, and it stays there.
 */
#define TERMINA__RTEMS__QUIESCE_TIMEOUT_NS 1000000U

#define TERMINA__RTEMS__NO_CORE UINT32_MAX

//! Core that quiesced the system, TERMINA__RTEMS__NO_CORE before
static atomic_uint_least32_t termina__rtems__exec__quiesce_owner = TERMINA__RTEMS__NO_CORE;

//! One bit per core that has parked
static atomic_uint_least32_t termina__rtems__exec__parked_cores = 0U;

void termina__rtems__exec__mark_parked(void) {

    rtems_interrupt_level level;

    rtems_interrupt_local_disable(level);
    (void) level;

    (void) atomic_fetch_or(&termina__rtems__exec__parked_cores,
                           (uint_least32_t)1U << rtems_scheduler_get_processor());

}

_Noreturn void termina__rtems__exec__park(void) {

    termina__rtems__exec__mark_parked();

    for (;;) {
    }

}

#endif

void termina__os__exec__quiesce(void) {

    rtems_interrupt_level level;

    // On a single processor this stops preemption as well, since dispatch
    // happens on interrupt exit. The level is not restored, because both the
    // exception path and a handover never come back.
    rtems_interrupt_local_disable(level);
    (void) level;

#if defined(RTEMS_SMP)

    const uint_least32_t self = rtems_scheduler_get_processor();
    uint_least32_t owner = TERMINA__RTEMS__NO_CORE;

    if (atomic_compare_exchange_strong(&termina__rtems__exec__quiesce_owner,
                                       &owner, self)) {

        // This core is the first: the other cores take the shutdown request in
        // their fatal extension, which marks them as parked
        const uint_least32_t others =
            (((uint_least32_t)1U << rtems_scheduler_get_processor_maximum()) - 1U)
            & ~((uint_least32_t)1U << self);
        const rtems_counter_ticks limit =
            rtems_counter_nanoseconds_to_ticks(TERMINA__RTEMS__QUIESCE_TIMEOUT_NS);
        const rtems_counter_ticks start = rtems_counter_read();

        _SMP_Request_shutdown();

        while (((atomic_load(&termina__rtems__exec__parked_cores) & others) != others)
               && (rtems_counter_difference(rtems_counter_read(), start) < limit)) {
        }

    } else if (owner != self) {

        // Another core is already handling an exception
        termina__rtems__exec__park();

    } else {

        // A second call on the core that quiesced: nothing else runs already

    }

#endif

}
