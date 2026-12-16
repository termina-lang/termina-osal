/**
 * @file
 * @ingroup termina__osal__shared
 *
 * @brief Buffers and descriptor of the execution trace.
 */

#include "config.h"

#include <termina.h>

#include <string.h>

// The decoder extends each timestamp from the item before it, and the UPTIME
// item of each tick bounds the gap between two items. The tick therefore has
// to be shorter than a turn of the 28 bits of the timestamps.
_Static_assert((uint64_t)TERMINA__TIME__MICROSECONDS_PER_TICK * TERMINA__PLATFORM__TRACE__FREQUENCY
                   < (1ULL << 28U) * 1000000ULL,
               "the tick is too long for the timestamps of the trace: shorten microseconds-per-tick");

TERMINA__TRACE__PLACEMENT termina__trace__buffer_t termina__trace__buffers[TERMINA__PLATFORM__CORES];

TERMINA__TRACE__PLACEMENT termina__trace__header_t termina__trace__header;

// Value of the counter at the last UPTIME item of each core.
static uint32_t termina__shared__trace__last[TERMINA__PLATFORM__CORES];

// Wraps of the counter of each core since the start.
static uint32_t termina__shared__trace__wraps[TERMINA__PLATFORM__CORES];

void termina__trace__init(void) {

    static const uint8_t magic[8] = { 'T', 'R', 'M', 'T', 'R', 'A', 'C', 'E' };

    (void)memcpy(termina__trace__header.magic, magic, sizeof(magic));
    termina__trace__header.version = TERMINA__TRACE__VERSION;
    termina__trace__header.cores = TERMINA__PLATFORM__CORES;
    termina__trace__header.items = TERMINA__TRACE__ITEMS;
    termina__trace__header.frequency = TERMINA__PLATFORM__TRACE__FREQUENCY;
    termina__trace__header.tick = TERMINA__TIME__MICROSECONDS_PER_TICK;
    termina__trace__header.buffers = &termina__trace__buffers[0U];

    for (termina__core_t core = 0U; core < TERMINA__PLATFORM__CORES; core = core + 1U) {
        termina__trace__buffers[core].head = 0U;
        termina__trace__buffers[core].reserved = 0U;
        termina__shared__trace__last[core] = 0U;
        termina__shared__trace__wraps[core] = 0U;
    }

    termina__trace__uptime();

    // Unrolled: a loop would add its own cost to the gaps between the points.
    termina__trace__point(TERMINA__TRACE__POINT__CALIBRATION);
    termina__trace__point(TERMINA__TRACE__POINT__CALIBRATION);
    termina__trace__point(TERMINA__TRACE__POINT__CALIBRATION);
    termina__trace__point(TERMINA__TRACE__POINT__CALIBRATION);
    termina__trace__point(TERMINA__TRACE__POINT__CALIBRATION);
    termina__trace__point(TERMINA__TRACE__POINT__CALIBRATION);
    termina__trace__point(TERMINA__TRACE__POINT__CALIBRATION);
    termina__trace__point(TERMINA__TRACE__POINT__CALIBRATION);
    termina__trace__point(TERMINA__TRACE__POINT__CALIBRATION);
    termina__trace__point(TERMINA__TRACE__POINT__CALIBRATION);
    termina__trace__point(TERMINA__TRACE__POINT__CALIBRATION);
    termina__trace__point(TERMINA__TRACE__POINT__CALIBRATION);
    termina__trace__point(TERMINA__TRACE__POINT__CALIBRATION);
    termina__trace__point(TERMINA__TRACE__POINT__CALIBRATION);
    termina__trace__point(TERMINA__TRACE__POINT__CALIBRATION);
    termina__trace__point(TERMINA__TRACE__POINT__CALIBRATION);

    return;

}

void termina__trace__uptime(void) {

    const termina__os__trace__lock_t lock = termina__os__trace__lock();
    const termina__core_t core = termina__os__core__current();
    const uint32_t now = termina__platform__trace__now();

    if (now < termina__shared__trace__last[core]) {
        termina__shared__trace__wraps[core] = termina__shared__trace__wraps[core] + 1U;
    }

    termina__shared__trace__last[core] = now;

    // Data: the wraps above the upper 4 bits of the counter, which are bits 28
    // to 59 of the counter extended with its wraps.
    termina__shared__trace__write(core,
                                  (now << TERMINA__TRACE__KIND_BITS) | TERMINA__TRACE__KIND__UPTIME,
                                  (termina__shared__trace__wraps[core] << 4U) | (now >> 28U));

    termina__os__trace__unlock(lock);

    return;

}
