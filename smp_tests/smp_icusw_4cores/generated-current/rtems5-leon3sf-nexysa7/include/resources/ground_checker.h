#ifndef RESOURCES__GROUND_CHECKER_H__
#define RESOURCES__GROUND_CHECKER_H__

#include <termina.h>

#include "common/pus.h"
#include "lib/test.h"
#include "lib/uplink.h"
#include "resources/tm_store.h"

#include "option.h"
#include "status.h"

typedef struct {
    termina__resource_lock_type_t _lock_type;
    _Bool finished;
    uint32_t reports_out_of_order;
    uint32_t last_report;
    _Bool mon_1_on_done;
    uint32_t reports_after_on;
    uint32_t reports_while_off;
    _Bool hk_on_done;
    _Bool hk_off_done;
    uint32_t reports_not_2;
    uint32_t reports_interval_2;
    _Bool interval_2_done;
    uint32_t early_events_1;
    uint32_t limit_events_1;
    uint32_t limit_events_0;
    uint32_t startup_events;
    uint32_t alive_reports;
    uint32_t exec_reports;
    uint32_t acc_reports;
} CGroundChecker;

void CGroundChecker__final_check(const termina__event_t * const termina__ev,
                                 void * const termina__this,
                                 const uint32_t lost);

void CGroundChecker__receive(const termina__event_t * const termina__ev,
                             void * const termina__this,
                             const TMDescriptor * const packet,
                             const uint32_t word);

#endif
