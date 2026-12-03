
#include "resources/ground_checker.h"

static void CGroundChecker__event(const termina__event_t * const termina__ev,
                                  CGroundChecker * const self,
                                  const TMDescriptor * const packet);

static void CGroundChecker__housekeeping(const termina__event_t * const termina__ev,
                                         CGroundChecker * const self,
                                         const TMDescriptor * const packet);

static void CGroundChecker__verification(const termina__event_t * const termina__ev,
                                         CGroundChecker * const self,
                                         const TMDescriptor * const packet);

static void CGroundChecker__event(const termina__event_t * const termina__ev,
                                  CGroundChecker * const self,
                                  const TMDescriptor * const packet) {
    
    (void)termina__ev;

    if (packet->subtype == 1U) {
        
        if (packet->data[0U] == 1U) {
            
            self->startup_events = self->startup_events + 1U;

        }

    } else if (packet->data[1U] == 0U) {
        
        self->limit_events_0 = self->limit_events_0 + 1U;

    } else {
        
        self->limit_events_1 = self->limit_events_1 + 1U;

        if (self->mon_1_on_done == false) {
            
            self->early_events_1 = self->early_events_1 + 1U;

        }

    }

    return;

}

void CGroundChecker__final_check(const termina__event_t * const termina__ev,
                                 void * const termina__this,
                                 const uint32_t lost) {
    
    CGroundChecker * self = (CGroundChecker *)termina__this;

    termina__lock_t termina__lock = termina__resource__lock(&termina__ev->owner,
                                                            &self->_lock_type);

    if (self->finished == false) {
        
        test_log(30U, self->acc_reports);

        test_check(self->acc_reports == 11U, 22U);

        test_log(31U, self->exec_reports);

        test_check(self->exec_reports == 8U, 23U);

        test_check(self->alive_reports == 2U, 24U);

        test_check(self->startup_events == 1U, 25U);

        test_check(self->limit_events_0 == 1U, 26U);

        test_check(self->limit_events_1 == 1U && self->early_events_1 == 0U,
                   27U);

        test_log(32U, self->reports_interval_2);

        test_check(self->reports_interval_2 > 0U && self->reports_not_2 <= 1U,
                   28U);

        test_log(33U, self->reports_while_off);

        test_check(self->reports_while_off <= 1U, 29U);

        test_log(34U, self->reports_after_on);

        test_check(self->reports_after_on > 0U, 30U);

        test_check(self->reports_out_of_order == 0U, 31U);

        test_check(lost == 0U, 32U);

        self->finished = true;

        test_done(2U);

    }

    termina__resource__unlock(&termina__ev->owner, &self->_lock_type,
                              termina__lock);

    return;

}

static void CGroundChecker__housekeeping(const termina__event_t * const termina__ev,
                                         CGroundChecker * const self,
                                         const TMDescriptor * const packet) {
    
    (void)termina__ev;

    const uint32_t interval = packet->data[1U];

    const uint32_t count = packet->data[2U];

    if (count <= self->last_report) {
        
        self->reports_out_of_order = self->reports_out_of_order + 1U;

    }

    self->last_report = count;

    if (self->hk_on_done) {
        
        self->reports_after_on = self->reports_after_on + 1U;

    } else if (self->hk_off_done) {
        
        self->reports_while_off = self->reports_while_off + 1U;

    } else {
        

    }

    if (self->interval_2_done) {
        
        if (interval == 2U) {
            
            self->reports_interval_2 = self->reports_interval_2 + 1U;

        } else {
            
            self->reports_not_2 = self->reports_not_2 + 1U;

        }

    }

    return;

}

static void CGroundChecker__verification(const termina__event_t * const termina__ev,
                                         CGroundChecker * const self,
                                         const TMDescriptor * const packet) {
    
    (void)termina__ev;

    const uint32_t seq = packet->data[0U];

    const uint32_t code = packet->data[1U];

    if (packet->subtype == 1U) {
        
        self->acc_reports = self->acc_reports + 1U;

        test_check(expected_acceptance(seq) == 0U, 20U);

    } else if (packet->subtype == 2U) {
        
        self->acc_reports = self->acc_reports + 1U;

        test_check(expected_acceptance(seq) == code, 20U);

    } else if (packet->subtype == 7U) {
        
        self->exec_reports = self->exec_reports + 1U;

        test_check(expected_execution(seq) == 0U, 21U);

        if (seq == 6U) {
            
            self->interval_2_done = true;

        } else if (seq == 8U) {
            
            self->hk_off_done = true;

        } else if (seq == 9U) {
            
            self->hk_on_done = true;

        } else if (seq == 10U) {
            
            self->mon_1_on_done = true;

        } else {
            

        }

    } else {
        
        self->exec_reports = self->exec_reports + 1U;

        test_check(expected_execution(seq) == code, 21U);

    }

    return;

}

void CGroundChecker__receive(const termina__event_t * const termina__ev,
                             void * const termina__this,
                             const TMDescriptor * const packet,
                             const uint32_t word) {
    
    CGroundChecker * self = (CGroundChecker *)termina__this;

    termina__lock_t termina__lock = termina__resource__lock(&termina__ev->owner,
                                                            &self->_lock_type);

    if (self->finished == false) {
        
        test_log((uint32_t)(packet->service * 100U) + packet->subtype, word);

    }

    if (packet->service == 1U) {
        
        CGroundChecker__verification(termina__ev, self, packet);

    } else if (packet->service == 3U) {
        
        CGroundChecker__housekeeping(termina__ev, self, packet);

    } else if (packet->service == 5U) {
        
        CGroundChecker__event(termina__ev, self, packet);

    } else if (packet->service == 17U) {
        
        self->alive_reports = self->alive_reports + 1U;

    } else {
        
        test_check(false, 20U);

    }

    termina__resource__unlock(&termina__ev->owner, &self->_lock_type,
                              termina__lock);

    return;

}
