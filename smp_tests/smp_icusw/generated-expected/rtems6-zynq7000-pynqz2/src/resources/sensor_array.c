
#include "resources/sensor_array.h"

static uint32_t CEmuSensorArray__get_random_u32(const termina__event_t * const termina__ev,
                                                CEmuSensorArray * const self);

static uint32_t CEmuSensorArray__get_random_u32(const termina__event_t * const termina__ev,
                                                CEmuSensorArray * const self) {
    
    (void)termina__ev;

    uint32_t next = self->seed;

    uint32_t rnd;

    next = next * 1103515245U;

    next = next + 12345U;

    rnd = (uint32_t)(next / 65536U) % 2048U;

    self->seed = next;

    return rnd;

}

void CEmuSensorArray__get_sensor_value(const termina__event_t * const termina__ev,
                                       void * const termina__this,
                                       const size_t idx, const uint32_t sample,
                                       Option__u32 * const value) {
    
    CEmuSensorArray * self = (CEmuSensorArray *)termina__this;

    termina__lock_t termina__lock = termina__resource__lock(&termina__ev->owner,
                                                            &self->_lock_type);

    (*value)._variant = Option__None;

    if (idx == 0U) {
        
        (*value)._variant = Option__Some;
        (*value).Some._0 = 20U + sample;

    } else if (idx == 1U) {
        
        (*value)._variant = Option__Some;
        (*value).Some._0 = 25U + sample;

    } else if (idx < 10U) {
        
        (*value)._variant = Option__Some;
        (*value).Some._0 = CEmuSensorArray__get_random_u32(termina__ev, self);

    } else {
        

    }

    termina__resource__unlock(&termina__ev->owner, &self->_lock_type,
                              termina__lock);

    return;

}
