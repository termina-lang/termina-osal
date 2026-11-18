
#include "lib/uplink.h"

uint32_t uplink_time(const uint32_t number) {
    
    uint32_t tick;

    if (number == 0U) {
        
        tick = 3U;

    } else if (number == 1U) {
        
        tick = 5U;

    } else if (number == 2U) {
        
        tick = 7U;

    } else if (number == 3U) {
        
        tick = 9U;

    } else if (number == 4U) {
        
        tick = 10U;

    } else if (number == 5U) {
        
        tick = 12U;

    } else if (number == 6U) {
        
        tick = 14U;

    } else if (number == 7U) {
        
        tick = 16U;

    } else if (number == 8U) {
        
        tick = 22U;

    } else if (number == 9U) {
        
        tick = 25U;

    } else {
        
        tick = 27U;

    }

    return tick;

}

void uplink_tc(const uint32_t number, TCDescriptor * const tc) {
    
    tc->apid = 50U;

    tc->seq = number + 1U;

    tc->service = 17U;

    tc->subtype = 1U;

    tc->data_len = 0U;

    for (size_t i = 0U; i < 4U; i = i + 1U) {
        
        tc->data[i] = 0U;

    }

    if (number == 1U) {
        
        tc->apid = 64U;

    } else if (number == 2U) {
        
        tc->service = 99U;

        tc->subtype = 1U;

    } else if (number == 3U) {
        
        tc->service = 3U;

        tc->subtype = 31U;

    } else if (number == 4U) {
        
        tc->service = 12U;

        tc->subtype = 2U;

        tc->data_len = 1U;

        tc->data[0U] = 1U;

    } else if (number == 5U) {
        
        tc->service = 3U;

        tc->subtype = 31U;

        tc->data_len = 1U;

        tc->data[0U] = 2U;

    } else if (number == 6U) {
        
        tc->service = 3U;

        tc->subtype = 31U;

        tc->data_len = 1U;

        tc->data[0U] = 0U;

    } else if (number == 7U) {
        
        tc->service = 3U;

        tc->subtype = 6U;

    } else if (number == 8U) {
        
        tc->service = 3U;

        tc->subtype = 5U;

    } else if (number == 9U) {
        
        tc->service = 12U;

        tc->subtype = 1U;

        tc->data_len = 1U;

        tc->data[0U] = 1U;

    } else {
        

    }

    return;

}

uint32_t expected_acceptance(const uint32_t seq) {
    
    uint32_t code;

    if (seq == 2U) {
        
        code = 1U;

    } else if (seq == 3U) {
        
        code = 2U;

    } else if (seq == 4U) {
        
        code = 3U;

    } else {
        
        code = 0U;

    }

    return code;

}

uint32_t expected_execution(const uint32_t seq) {
    
    uint32_t code = 0U;

    if (seq == 7U) {
        
        code = 10U;

    }

    return code;

}
