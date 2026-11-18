
#include <termina.h>
#include <termina/os/rtems/interrupt.h>

#include <rtems.h>

// Only the SMP build of RTEMS routes interrupts to cores
#if defined(RTEMS_SMP)

#include <sys/cpuset.h>

void termina__rtems__platform__interrupt_set_core(const rtems_vector_number vector,
                                                  const termina__core_t core,
                                                  termina__error_code_t * const status) {

    rtems_interrupt_attributes attributes;
    cpu_set_t affinity;

    *status = termina__error__none;

    if ((core >= rtems_scheduler_get_processor_maximum())
        || (rtems_interrupt_get_attributes(vector, &attributes) != RTEMS_SUCCESSFUL)) {

        *status = termina__error__invalid_id;

    } else if (!attributes.can_set_affinity) {

        // The vector stays on the boot core: fine only if that was asked for
        if (0U != core) {
            *status = termina__error__os_failure;
        }

    } else {

        // The cpuset macros take the core as an int
        CPU_ZERO(&affinity);
        CPU_SET((int)core, &affinity);

        if (rtems_interrupt_set_affinity(vector, sizeof(affinity), &affinity)
            != RTEMS_SUCCESSFUL) {

            *status = termina__error__os_failure;

        } else if ((rtems_interrupt_get_affinity(vector, sizeof(affinity), &affinity)
                    != RTEMS_SUCCESSFUL)
                   || (CPU_COUNT(&affinity) != 1) || !CPU_ISSET((int)core, &affinity)) {

            // Read back: no board support package routes it anywhere else
            *status = termina__error__os_failure;

        }

    }

}

#endif
