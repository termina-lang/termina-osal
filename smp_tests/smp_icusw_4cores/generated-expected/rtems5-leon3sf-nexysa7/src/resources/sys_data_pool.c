
#include "resources/sys_data_pool.h"

void CSystemDataPool__get_param(const termina__event_t * const termina__ev,
                                void * const termina__this, const size_t idx,
                                Option__u32 * const value) {
    
    CSystemDataPool * self = (CSystemDataPool *)termina__this;

    termina__lock_t termina__lock = termina__resource__lock(&termina__ev->owner,
                                                            &self->_lock_type);

    (*value)._variant = Option__None;

    if (idx < 10U) {
        
        (*value)._variant = Option__Some;
        (*value).Some._0 = self->param_values[idx];

    }

    termina__resource__unlock(&termina__ev->owner, &self->_lock_type,
                              termina__lock);

    return;

}

void CSystemDataPool__set_param(const termina__event_t * const termina__ev,
                                void * const termina__this, const size_t idx,
                                const uint32_t value) {
    
    CSystemDataPool * self = (CSystemDataPool *)termina__this;

    termina__lock_t termina__lock = termina__resource__lock(&termina__ev->owner,
                                                            &self->_lock_type);

    if (idx < 10U) {
        
        self->param_values[idx] = value;

    }

    termina__resource__unlock(&termina__ev->owner, &self->_lock_type,
                              termina__lock);

    return;

}
