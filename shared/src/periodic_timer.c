
#include <termina.h>

#include <termina/shared/periodic_timer.h>
#include <termina/shared/task.h>

termina__shared__periodic_timer_t termina__shared__periodic_timer_object_table[TERMINA__SHARED__PERIODIC_TIMER_TABLE_SIZE];

static const termina__core_t termina__shared__periodic_timer_cores[TERMINA__SHARED__PERIODIC_TIMER_TABLE_SIZE]
    = TERMINA__APP_CONFIG__PERIODIC_TIMER_CORES;

void termina__periodic_timer__init(const termina__id_t timer_id,
                                    const termina__id_t emitter_id,
                                    const termina__periodic_timer_connection_t * const connection,
                                    const TimeVal * const period,
                                    termina__error_code_t * const status) {

    *status = termina__error__none;

    if (!termina__shared__timer__is_valid_id(timer_id)) {

        *status = termina__error__invalid_id;

    }

    if (termina__error__none == *status) {

        termina__shared__periodic_timer_t * timer = termina__shared__timer__get_timer(timer_id);

        timer->emitter_id = emitter_id;
        timer->timer_id = timer_id;
        timer->connection = *connection;
        timer->period = *period;
        timer->core = termina__shared__periodic_timer_cores[timer_id];

        if (TERMINA__APP_CONFIG__CORES <= timer->core) {

            *status = termina__error__invalid_id;

        } else {

            termina__periodic_timer_os__init(timer_id, status);

        }

    }

    if (termina__error__none != *status) {

        *status = termina__error__timer_init;

    }

    return;

}
