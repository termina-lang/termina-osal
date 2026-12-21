/**
 * @file
 * @ingroup termina__osal__shared
 *
 * @brief Recorder of the execution trace: items, buffers and producer.
 *
 * Each core writes in a buffer of its own. An item holds the timestamp in the
 * upper 28 bits of its first word and the kind in the lower 4, and the data in
 * its second word. The head of a buffer counts the items written and never
 * wraps to the capacity, so a reader on the host knows how many it has lost.
 */

#ifndef TERMINA__SHARED__TRACE_H__
#define TERMINA__SHARED__TRACE_H__

#include "platform.h"

#include <termina/types.h>

#include <termina/os/core.h>
#include <termina/os/trace.h>
#include <termina/platform/trace.h>

/** @brief Version of the layout of the trace. */
#define TERMINA__TRACE__VERSION 1U

/** @brief Bits of the first word of an item that hold the kind. */
#define TERMINA__TRACE__KIND_BITS 4U

/** @brief Instrumentation point; data: identifier of the point. */
#define TERMINA__TRACE__KIND__POINT 0U
/** @brief Start of an activation; data: identifier of the emitter. */
#define TERMINA__TRACE__KIND__EVENT 1U
/** @brief Thread switch; data: identifier of the thread that enters. */
#define TERMINA__TRACE__KIND__THREAD_SWITCH 2U
/** @brief Interrupt entry; data: vector. */
#define TERMINA__TRACE__KIND__IRQ_ENTRY 3U
/** @brief Interrupt exit; data: vector. */
#define TERMINA__TRACE__KIND__IRQ_EXIT 4U
/** @brief Written at each tick; data: bits 28 to 59 of the counter. */
#define TERMINA__TRACE__KIND__UPTIME 5U

/**
 * @brief Identifier of the calibration points, which the transpiler does not
 *        give to any point of the application.
 */
#define TERMINA__TRACE__POINT__CALIBRATION 0U

/**
 * @brief Vector of the interrupt entries and exits around the routines that
 *        run inside the interrupt of the clock, which no vector takes.
 */
#define TERMINA__TRACE__IRQ__CLOCK 0xFFFFFFFFU

_Static_assert((TERMINA__TRACE__ITEMS & (TERMINA__TRACE__ITEMS - 1U)) == 0U,
               "TERMINA__TRACE__ITEMS must be a power of two");

/**
 * @brief Item of the trace.
 */
typedef struct {

    //! Timestamp in the upper 28 bits, kind in the lower 4.
    uint32_t stamp;
    //! Data of the item, according to its kind.
    uint32_t data;

} termina__trace__item_t;

/**
 * @brief Buffer of the trace of one core.
 */
typedef struct {

    //! Number of items written since the start, modulo 2^32.
    volatile uint32_t head;
    //! Keeps the items aligned to 8 bytes.
    uint32_t reserved;
    //! Ring of items, indexed by the head modulo the capacity.
    termina__trace__item_t items[TERMINA__TRACE__ITEMS];

} termina__trace__buffer_t;

/**
 * @brief Descriptor of the trace that the reader on the host checks.
 */
typedef struct {

    //! "TRMTRACE".
    uint8_t magic[8];
    //! Version of the layout, TERMINA__TRACE__VERSION.
    uint32_t version;
    //! Number of buffers, one per core.
    uint32_t cores;
    //! Capacity of each buffer, in items.
    uint32_t items;
    //! Frequency of the counter of the timestamps, in hertz.
    uint32_t frequency;
    //! Period of the tick that writes the UPTIME items, in microseconds.
    uint32_t tick;
    //! Buffers of the cores.
    termina__trace__buffer_t * buffers;

} termina__trace__header_t;

/** @brief Buffers of the trace, one per core. */
extern TERMINA__TRACE__PLACEMENT termina__trace__buffer_t termina__trace__buffers[TERMINA__PLATFORM__CORES];

/** @brief Descriptor of the trace, written by termina__trace__init(). */
extern TERMINA__TRACE__PLACEMENT termina__trace__header_t termina__trace__header;

/**
 * @brief Writes the descriptor of the trace, empties its buffers, and writes
 *        an `UPTIME` item followed by 16 calibration points.
 *
 * Called once at start-up, before any other item is produced. The buffers may
 * sit in memory that the loader does not clear. The calibration points follow
 * each other with nothing in between, so the gap between two of them is the
 * cost of a point, which the decoder subtracts from the intervals.
 */
void termina__trace__init(void);

/**
 * @brief Writes an `UPTIME` item, which lets the reader extend the timestamps
 *        beyond their 28 bits.
 *
 * Called at each tick of the operating system. The counter of the platform
 * has 32 bits, and the call counts its wraps, so it has to run at least once
 * per wrap.
 */
void termina__trace__uptime(void);

/**
 * @brief Writes an item in the buffer of a core, with the trace lock taken.
 *
 * @param[in]  core   Core of the caller.
 * @param[in]  stamp  Timestamp and kind of the item.
 * @param[in]  data   Data of the item.
 */
static inline void termina__shared__trace__write(const termina__core_t core,const uint32_t stamp, const uint32_t data) {

    termina__trace__buffer_t * const buffer = &termina__trace__buffers[core];
    const uint32_t head = buffer->head;
    termina__trace__item_t * const item = &buffer->items[head & (TERMINA__TRACE__ITEMS - 1U)];

    item->stamp = stamp;
    item->data = data;

    // The item is complete before the head that makes it visible.
    termina__platform__trace__barrier();

    buffer->head = head + 1U;

}

/**
 * @brief Writes an item in the buffer of the current core.
 *
 * @param[in]  kind  Kind of the item, one of TERMINA__TRACE__KIND__*.
 * @param[in]  data  Data of the item.
 */
static inline void termina__shared__trace__produce(const uint32_t kind, const uint32_t data) {

    const termina__os__trace__lock_t lock = termina__os__trace__lock();

    termina__shared__trace__write(termina__os__core__current(),
                                  (termina__platform__trace__now() << TERMINA__TRACE__KIND_BITS) | kind,
                                  data);

    termina__os__trace__unlock(lock);

}

#endif // TERMINA__SHARED__TRACE_H__
