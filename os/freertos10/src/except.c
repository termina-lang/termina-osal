#include <termina.h>
#include <termina/shared/except.h>
#include <termina/os/freertos10/except.h>
#include <termina/os/freertos10/task.h>

#include <FreeRTOS.h>
#include <task.h>

#include <stdint.h>

void termina__os__except__init_emitter(void) {

    // Nothing to do for FreeRTOS
    return;

}

void termina__os__except__set_cause(const termina__enum__Exception_t variant) {

    // Nothing to do for FreeRTOS
    (void)variant;

}

void vApplicationStackOverflowHook(TaskHandle_t xTask, char * pcTaskName) {

    (void)pcTaskName;

    termina__except__stack_overflow(termina__freertos__task__find_task(xTask));

}

void termina__freertos__except__assert_failed(void) {

    termina__except__kernel_failure(
        TERMINA__FREERTOS__KERNEL_FAILURE__ASSERT,
        (size_t)(uintptr_t)__builtin_return_address(0));

}
