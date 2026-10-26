
#include <termina.h>
#include <termina/shared/lock.h>

#include <rtems.h>

typedef struct {

    //! The lock: interrupts disabled on the local processor plus, on SMP, a
    //! ticket lock that excludes the other processors
    rtems_interrupt_lock lock;

    //! Context of the current acquisition, owned by the holder of the lock
    rtems_interrupt_lock_context context;

} termina__rtems__irq_lock_t;

static termina__rtems__irq_lock_t termina__rtems__irq_lock_table[TERMINA__SHARED__IRQ_LOCK_TABLE_SIZE];

void termina__os__irq_lock__init(const termina__id_t lock_id,
                                 termina__error_code_t * const status) {

    // On a single processor the initialization expands to nothing and
    // does not use the identifier
    (void)lock_id;

    *status = termina__error__none;

    rtems_interrupt_lock_initialize(&termina__rtems__irq_lock_table[lock_id].lock,
                                    "termina");

}


termina__lock_t termina__os__irq_lock(const termina__id_t lock_id) {

    termina__rtems__irq_lock_t * irq_lock = &termina__rtems__irq_lock_table[lock_id];
    rtems_interrupt_lock_context context;

    // Disables the interrupts of this processor, keeps their previous level
    // in the context and, on SMP, takes the ticket lock
    rtems_interrupt_lock_acquire(&irq_lock->lock, &context);

    // Stored only once the lock is held: the acquire writes its context while
    // it waits for the lock, so the shared entry cannot be passed to it
    irq_lock->context = context;

    // The level the acquire saved, returned as before. The release takes it
    // from the context, not from this value. RTEMS has no call to read it:
    // the field sits in the SMP lock context on SMP and in the context itself
    // otherwise (the same in RTEMS 5 and 6).
#if defined(RTEMS_SMP)
    return context.Lock_context.isr_level;
#else
    return context.isr_level;
#endif

}

void termina__os__irq_unlock(const termina__id_t lock_id,
                             const termina__lock_t level) {

    termina__rtems__irq_lock_t * irq_lock = &termina__rtems__irq_lock_table[lock_id];
    rtems_interrupt_lock_context context = irq_lock->context;

    // The same level as the one in the context
    (void)level;

    // Releases the ticket lock on SMP and restores the level of the acquire
    rtems_interrupt_lock_release(&irq_lock->lock, &context);

}
