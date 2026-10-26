#ifndef TERMINA__SHARED__LOCK_H__
#define TERMINA__SHARED__LOCK_H__

#include "config.h"

#include <termina.h>

#include <stdbool.h>

#ifndef TERMINA__APP_CONFIG__IRQ_LOCKS
#error "config.h must define TERMINA__APP_CONFIG__IRQ_LOCKS"
#else
#if (TERMINA__APP_CONFIG__IRQ_LOCKS > 0)

/**
 * \brief Size of the interrupt lock object tables.
 */
#define TERMINA__SHARED__IRQ_LOCK_TABLE_SIZE TERMINA__APP_CONFIG__IRQ_LOCKS

/**
 * \brief Checks whether an interrupt lock identifier is valid.
 *
 * @param[in] lock_id the interrupt lock identifier.
 *
 * @return true if the identifier is less than the number of interrupt locks
 *         defined in the application, false otherwise.
 */
static inline bool termina__shared__irq_lock__is_valid_id(const termina__id_t lock_id) {
    return (lock_id < TERMINA__APP_CONFIG__IRQ_LOCKS);
}

#else

// The application defines no interrupt locks. ISO C does not allow arrays of
// size zero, so the tables keep one unused element, and no identifier is valid.
#define TERMINA__SHARED__IRQ_LOCK_TABLE_SIZE 1U

static inline bool termina__shared__irq_lock__is_valid_id(const termina__id_t lock_id) {
    (void)lock_id;
    return false;
}

#endif
#endif

/**
 * \brief Initializes an interrupt lock.
 *
 * This function shall be implemented for each operating system. The
 * identifier has been validated by the upper layer.
 *
 * @param[in]  lock_id  the identifier of the interrupt lock.
 * @param[out] status   Zero if OK or another value in case of an error.
 */
void termina__os__irq_lock__init(const termina__id_t lock_id,
                                 termina__error_code_t * const status);

/**
 * \brief Takes an interrupt lock. It protects a resource shared by tasks and
 *        event handlers: interrupts are disabled on the calling processor
 *        and, on a multiprocessor, the lock also excludes the other ones.
 *
 * @param[in] lock_id the identifier of the interrupt lock.
 *
 * @return The value that must be passed to termina__os__irq_unlock.
 */
termina__lock_t termina__os__irq_lock(const termina__id_t lock_id);

/**
 * \brief Releases an interrupt lock taken with termina__os__irq_lock.
 *
 * @param[in] lock_id the identifier of the interrupt lock.
 * @param[in] level   the value that termina__os__irq_lock returned.
 */
void termina__os__irq_unlock(const termina__id_t lock_id,
                             const termina__lock_t level);

#endif // TERMINA__SHARED__LOCK_H__
