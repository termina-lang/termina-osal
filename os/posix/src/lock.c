
#include <termina.h>

#include <termina/shared/lock.h>
#include <termina/os/posix/signal.h>

void termina__os__irq_lock__init(const termina__id_t lock_id,
                                 termina__error_code_t * const status) {

    (void)lock_id;

    *status = termina__error__none;

}
    

termina__lock_t termina__os__irq_lock(const termina__id_t lock_id) {

    // A single process: blocking the signals excludes everything
    (void)lock_id;

    termina__posix__signal__disable();

    return 0;

}

void termina__os__irq_unlock(const termina__id_t lock_id,
                             const termina__lock_t irq_lock) {

    (void)lock_id;
    (void)irq_lock;

    termina__posix__signal__enable();

}
