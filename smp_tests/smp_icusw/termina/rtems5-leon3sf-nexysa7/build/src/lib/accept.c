
#include "lib/accept.h"

Status__u32 accept_tc(const TCDescriptor * const tc) {
    
    Status__u32 status = { ._variant = Status__Success };

    size_t needed = 0U;

    _Bool known;

    if (tc->service == 17U) {
        
        known = tc->subtype == 1U;

    } else if (tc->service == 3U) {
        
        if (tc->subtype == 5U) {
            
            known = true;

        } else if (tc->subtype == 6U) {
            
            known = true;

        } else if (tc->subtype == 31U) {
            
            known = true;

            needed = 1U;

        } else {
            
            known = false;

        }

    } else if (tc->service == 12U) {
        
        known = tc->subtype == 1U || tc->subtype == 2U;

        needed = 1U;

    } else {
        
        known = false;

    }

    if (tc->apid != 50U) {
        
        status._variant = Status__Failure;
        status.Failure._0 = 1U;

    } else if (known == false) {
        
        status._variant = Status__Failure;
        status.Failure._0 = 2U;

    } else if (tc->data_len < needed) {
        
        status._variant = Status__Failure;
        status.Failure._0 = 3U;

    } else {
        

    }

    return status;

}

TMDescriptor verification_tm(const uint32_t subtype, const uint32_t seq,
                             const uint32_t code) {
    
    TMDescriptor packet = { .data = { 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U,
                                      0U, 0U }, .data_len = 2U, .service = 1U,
                            .subtype = subtype };

    packet.data[0U] = seq;

    packet.data[1U] = code;

    return packet;

}
