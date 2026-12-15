/**
 * @file
 * @ingroup termina__osal__platform
 *
 * @brief Counter, size, placement and barrier of the trace on the Zynq-7000.
 */

#ifndef TERMINA__PLATFORM__TRACE_H__
#define TERMINA__PLATFORM__TRACE_H__

#include <termina/types.h>

#if !defined(TERMINA__TRACE__ITEMS)
/**
 * @brief Capacity of each buffer, in items, a power of two. The non-cacheable
 *        region of the BSP holds 1 MB, and 2^16 items take 512 KB.
 */
#define TERMINA__TRACE__ITEMS 65536U
#endif

/**
 * @brief Placement of the buffers: the non-cacheable region of the BSP, in its
 *        section without load (BSP_NOCACHENOLOAD_SECTION).
 */
#define TERMINA__TRACE__PLACEMENT __attribute__((section(".bsp_noload_nocache")))

/**
 * @brief Frequency of the counter, in hertz: the global timer of the
 *        Cortex-A9 runs at PERIPHCLK (BSP_ARM_A9MPCORE_PERIPHCLK of the BSP).
 */
#define TERMINA__PLATFORM__TRACE__FREQUENCY 325000000U

/** @brief Lower word of the counter of the global timer (UG585, B.3). */
#define TERMINA__PLATFORM__TRACE__COUNTER_LOWER (*(volatile const uint32_t *)0xF8F00200U)

/**
 * @brief Barrier between the writes of an item and the write of the head. The
 *        `dmb` orders the writes in the memory system, and the `"memory"`
 *        clobber stops the compiler.
 */
#define termina__platform__trace__barrier() __asm__ volatile("dmb" ::: "memory")

/**
 * @brief Lower 32 bits of the global timer.
 */
static inline uint32_t termina__platform__trace__now(void) {

    return TERMINA__PLATFORM__TRACE__COUNTER_LOWER;

}

#endif // TERMINA__PLATFORM__TRACE_H__
