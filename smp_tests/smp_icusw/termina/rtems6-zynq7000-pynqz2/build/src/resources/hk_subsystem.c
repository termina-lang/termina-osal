
#include "resources/hk_subsystem.h"

uint32_t monitoring_limit(const size_t param) {
    
    uint32_t limit;

    if (param == 0U) {
        
        limit = 30U;

    } else {
        
        limit = 40U;

    }

    return limit;

}

void CHKSubsystem__hk_cycle(const termina__event_t * const termina__ev,
                            void * const termina__this) {
    
    CHKSubsystem * self = (CHKSubsystem *)termina__this;

    termina__lock_t termina__lock = termina__resource__lock(&termina__ev->owner,
                                                            &self->_lock_type);

    Option__u32 opt_value = { ._variant = Option__None };

    if (self->started == false) {
        
        TMDescriptor event = { .data = { 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U,
                                         0U, 0U }, .data_len = 1U,
                               .service = 5U, .subtype = 1U };

        event.data[0U] = 1U;

        self->tm_store_port.put(termina__ev, self->tm_store_port._that, &event);

        self->started = true;

    }

    for (size_t i = 0U; i < 10U; i = i + 1U) {
        
        self->sensor_array_port.get_sensor_value(termina__ev,
                                                 self->sensor_array_port._that,
                                                 i, self->samples, &opt_value);

        if (opt_value._variant == Option__Some) {
            
            const uint32_t v = opt_value.Some._0;

            self->sys_data_pool_port.set_param(termina__ev,
                                               self->sys_data_pool_port._that,
                                               i, v);

        } else {
            

        }

    }

    self->samples = self->samples + 1U;

    for (size_t p = 0U; p < 2U; p = p + 1U) {
        
        const uint32_t bit = (uint32_t)1U << (uint32_t)p;

        if ((uint32_t)(self->mon_enabled & bit) != 0U) {
            
            self->sys_data_pool_port.get_param(termina__ev,
                                               self->sys_data_pool_port._that,
                                               p, &opt_value);

            if (opt_value._variant == Option__Some) {
                
                const uint32_t v = opt_value.Some._0;

                const uint32_t limit = monitoring_limit(p);

                if (v > limit) {
                    
                    if ((uint32_t)(self->mon_above & bit) == 0U) {
                        
                        TMDescriptor event = { .data = { 0U, 0U, 0U, 0U, 0U, 0U,
                                                         0U, 0U, 0U, 0U, 0U,
                                                         0U }, .data_len = 4U,
                                               .service = 5U, .subtype = 4U };

                        event.data[0U] = 2U;

                        event.data[1U] = (uint32_t)p;

                        event.data[2U] = v;

                        event.data[3U] = limit;

                        self->tm_store_port.put(termina__ev,
                                                self->tm_store_port._that,
                                                &event);

                    }

                    self->mon_above = self->mon_above | bit;

                } else {
                    
                    self->mon_above = (uint32_t)(self->mon_above | bit) ^ bit;

                }

            } else {
                

            }

        }

    }

    self->interval_control = self->interval_control + 1U;

    if (self->interval_control >= self->interval) {
        
        self->interval_control = 0U;

        if (self->reports_enabled) {
            
            TMDescriptor report = { .data = { 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U,
                                              0U, 0U, 0U, 0U }, .data_len = 12U,
                                    .service = 3U, .subtype = 25U };

            self->report_count = self->report_count + 1U;

            report.data[0U] = 1U;

            report.data[1U] = self->interval;

            report.data[2U] = self->report_count;

            for (size_t i = 3U; i < 12U; i = i + 1U) {
                
                self->sys_data_pool_port.get_param(termina__ev,
                                                   self->sys_data_pool_port._that,
                                                   i - 3U, &opt_value);

                if (opt_value._variant == Option__Some) {
                    
                    const uint32_t v = opt_value.Some._0;

                    report.data[i] = v;

                } else {
                    

                }

            }

            self->tm_store_port.put(termina__ev, self->tm_store_port._that,
                                    &report);

        }

    }

    termina__resource__unlock(&termina__ev->owner, &self->_lock_type,
                              termina__lock);

    return;

}

void CHKSubsystem__set_interval(const termina__event_t * const termina__ev,
                                void * const termina__this,
                                const uint32_t interval,
                                uint32_t * const result) {
    
    CHKSubsystem * self = (CHKSubsystem *)termina__this;

    termina__lock_t termina__lock = termina__resource__lock(&termina__ev->owner,
                                                            &self->_lock_type);

    *result = 0U;

    if (interval == 0U) {
        
        *result = 10U;

    } else {
        
        self->interval = interval;

        self->interval_control = 0U;

    }

    termina__resource__unlock(&termina__ev->owner, &self->_lock_type,
                              termina__lock);

    return;

}

void CHKSubsystem__set_monitoring(const termina__event_t * const termina__ev,
                                  void * const termina__this,
                                  const uint32_t param, const _Bool enabled,
                                  uint32_t * const result) {
    
    CHKSubsystem * self = (CHKSubsystem *)termina__this;

    termina__lock_t termina__lock = termina__resource__lock(&termina__ev->owner,
                                                            &self->_lock_type);

    *result = 0U;

    if (param < 2U) {
        
        const uint32_t bit = (uint32_t)1U << param;

        if (enabled) {
            
            self->mon_enabled = self->mon_enabled | bit;

        } else {
            
            self->mon_enabled = (uint32_t)(self->mon_enabled | bit) ^ bit;

        }

        self->mon_above = (uint32_t)(self->mon_above | bit) ^ bit;

    } else {
        
        *result = 10U;

    }

    termina__resource__unlock(&termina__ev->owner, &self->_lock_type,
                              termina__lock);

    return;

}

void CHKSubsystem__set_reports(const termina__event_t * const termina__ev,
                               void * const termina__this,
                               const _Bool enabled) {
    
    CHKSubsystem * self = (CHKSubsystem *)termina__this;

    termina__lock_t termina__lock = termina__resource__lock(&termina__ev->owner,
                                                            &self->_lock_type);

    self->reports_enabled = enabled;

    termina__resource__unlock(&termina__ev->owner, &self->_lock_type,
                              termina__lock);

    return;

}
