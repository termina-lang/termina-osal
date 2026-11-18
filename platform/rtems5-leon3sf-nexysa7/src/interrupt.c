
#include <termina.h>
#include <termina/os/rtems/interrupt.h>

// Only the SMP build of RTEMS routes interrupts to cores
#if defined(RTEMS_SMP)

#include <bsp.h>
#include <bsp/irq.h>

void termina__rtems__platform__interrupt_set_core(const rtems_vector_number vector,
                                                  const termina__core_t core,
                                                  termina__error_code_t * const status) {

    const uint32_t cpu_count = rtems_scheduler_get_processor_maximum();

    *status = termina__error__none;

    // Only the range of the board support package: the install has already
    // rejected any other vector, and this keeps the mask macros inside their
    // register. Unsigned: a vector below the minimum wraps to a large value
    if (((vector - (rtems_vector_number)BSP_INTERRUPT_VECTOR_MIN)
         > ((rtems_vector_number)BSP_INTERRUPT_VECTOR_MAX - (rtems_vector_number)BSP_INTERRUPT_VECTOR_MIN))
        || (core >= cpu_count)) {

        *status = termina__error__invalid_id;

    } else {

        // Masks the other cores first: until the unmask below a pending
        // interrupt waits in the controller instead of reaching another core
        for (uint32_t cpu = 0U; cpu < cpu_count; cpu = cpu + 1U) {
            if (cpu != core) {
                BSP_Cpu_Mask_interrupt(vector, cpu);
            }
        }

        BSP_Cpu_Unmask_interrupt(vector, core);

    }

}

#endif
