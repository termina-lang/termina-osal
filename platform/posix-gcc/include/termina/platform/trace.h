/**
 * @file
 * @ingroup termina__osal__platform
 *
 * @brief Counter, size, placement and barrier of the trace on the host.
 */

#ifndef TERMINA__PLATFORM__TRACE_H__
#define TERMINA__PLATFORM__TRACE_H__

#include <termina/types.h>

#include <stdatomic.h>
#include <time.h>

#if !defined(TERMINA__TRACE__ITEMS)
/** @brief Capacity of each buffer, in items, a power of two. */
#define TERMINA__TRACE__ITEMS 65536U
#endif

/** @brief Placement of the buffers: `.bss`. */
#define TERMINA__TRACE__PLACEMENT

/** @brief Frequency of the counter, in hertz: one count per nanosecond. */
#define TERMINA__PLATFORM__TRACE__FREQUENCY 1000000000U

/**
 * @brief Barrier between the writes of an item and the write of the head. The
 *        host makes its writes visible in order, so the barrier only stops
 *        the compiler.
 */
#define termina__platform__trace__barrier() atomic_signal_fence(memory_order_release)

/**
 * @brief Lower 32 bits of the monotonic clock, in nanoseconds.
 */
static inline uint32_t termina__platform__trace__now(void) {

    struct timespec now;

    (void)clock_gettime(CLOCK_MONOTONIC, &now);

    return (uint32_t)(((uint64_t)now.tv_sec * 1000000000U) + (uint64_t)now.tv_nsec);

}

#endif // TERMINA__PLATFORM__TRACE_H__
