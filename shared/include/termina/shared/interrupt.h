#ifndef TERMINA__SHARED__INTERRUPT_H__
#define TERMINA__SHARED__INTERRUPT_H__

#include <termina.h>

typedef struct {

    //! Identifier of the event emitter
    termina__id_t emitter_id;

    //! Interrupt vector/identifier.
    termina__id_t interrupt_id;

    //! Source port of the interrupt event 
    termina__interrupt_connection_t connection;

    //! The only core that takes the interrupt (0 without SMP)
    termina__core_t core;

} termina__shared__interrupt_t;

#ifndef TERMINA__INTERRUPT__NUMBER_OF_INTERRUPTS
#error "config.h must define TERMINA__INTERRUPT__NUMBER_OF_INTERRUPTS"
#endif

/*
 * Core of each interrupt, indexed by its vector, as an array initializer, for
 * example { [5] = 2U, [9] = 1U }. Every interrupt goes to core 0 when config.h
 * does not define it.
 */
#ifndef TERMINA__APP_CONFIG__INTERRUPT_CORES
#define TERMINA__APP_CONFIG__INTERRUPT_CORES { 0U }
#endif

extern termina__shared__interrupt_t termina__shared__interrupt_object_table[TERMINA__INTERRUPT__NUMBER_OF_INTERRUPTS];

/**
 * \brief Initializes an interrupt.
 *        Operating system implementation-dependent function.
 * 
 * @param[in]   interrupt_id  the interrupt identifier/vector.
 */
void termina__interrupt_os__init(const termina__id_t interrupt_id,
                                  termina__error_code_t * const status);


#endif // TERMINA__SHARED__INTERRUPT_H__
