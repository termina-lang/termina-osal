
#include <termina.h>
#include <termina/shared/lock.h>

#include <FreeRTOS.h>
#include "task.h"

void termina__os__irq_lock__init(const termina__id_t lock_id,
                                 termina__error_code_t * const status) {

    (void)lock_id;

    *status = termina__error__none;

}


termina__lock_t termina__os__irq_lock(const termina__id_t lock_id) {

	termina__lock_t lock = 0;

    // A single processor: the critical section excludes everything
    (void)lock_id;

    if (xPortIsInsideInterrupt()) {

        // Lock interrupts from a handler
		lock = taskENTER_CRITICAL_FROM_ISR();

    } else {

        // Lock interrupts from a task
		taskENTER_CRITICAL();
		
    }

    return lock;

}

void termina__os__irq_unlock(const termina__id_t lock_id,
                             const termina__lock_t irq_lock) {

    (void)lock_id;

    if (xPortIsInsideInterrupt()) {

        // Unlock interrupts from a handler
		taskEXIT_CRITICAL_FROM_ISR(irq_lock);

    } else {

        // Unlock interrupts from a task
		taskEXIT_CRITICAL();

    } 

    return;

}
