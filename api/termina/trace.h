/**
 * @file
 * @ingroup termina__osal__api
 *
 * @brief Instrumentation points of the execution trace.
 *
 * The calls are empty unless `TERMINA__TRACE` is defined, and then
 * termina__trace__init() and termina__trace__uptime() are the functions of the
 * recorder.
 */

#ifndef TERMINA__TRACE_H__
#define TERMINA__TRACE_H__

#include <termina/types.h>

#if defined(TERMINA__TRACE)

#include <termina/shared/trace.h>

/**
 * @brief Records the instrumentation point `id`.
 */
#define termina__trace__point(id) \
    termina__shared__trace__produce(TERMINA__TRACE__KIND__POINT, (uint32_t)(id))

/**
 * @brief Records the emitter of the event `ev` that starts an activation.
 */
#define termina__trace__event(ev) \
    termina__shared__trace__produce(TERMINA__TRACE__KIND__EVENT, (uint32_t)((ev)->emitter_id))

/**
 * @brief Records the entry to the interrupt `vector`.
 */
#define termina__trace__irq_entry(vector) \
    termina__shared__trace__produce(TERMINA__TRACE__KIND__IRQ_ENTRY, (uint32_t)(vector))

/**
 * @brief Records the exit from the interrupt `vector`.
 */
#define termina__trace__irq_exit(vector) \
    termina__shared__trace__produce(TERMINA__TRACE__KIND__IRQ_EXIT, (uint32_t)(vector))

#else

#define termina__trace__init() ((void)0)

#define termina__trace__uptime() ((void)0)

#define termina__trace__point(id) ((void)0)

#define termina__trace__event(ev) ((void)0)

#define termina__trace__irq_entry(vector) ((void)0)

#define termina__trace__irq_exit(vector) ((void)0)

#endif

#endif // TERMINA__TRACE_H__
