/*
 * Test helpers of the SMP tests, declared for Termina in common/test.fin.
 *
 * patch.sh copies this file into the smp_patch/build folder of each test,
 * where the generated Makefile compiles it with the application.
 *
 * Output, one line each, checked by common/run_test.sh against the
 * expected.txt of the test:
 *   PASS <tag>                       first time a check passes
 *   FAIL <tag> <details>             every time a check fails
 *   LOG <tag> <value>                free trace
 *   DONE <id>                        first time a part of the test finishes
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

uint32_t test_core(void);
void test_expect_core(const uint32_t kind, const uint32_t expected,
                      const uint32_t tag);
void test_check(const bool ok, const uint32_t tag);
void test_log(const uint32_t tag, const uint32_t value);
void test_done(const uint32_t id);
void test_raise_irq(const uint32_t n);
uint32_t test_processors(void);
bool test_partitioned_schedulers(void);
void test_spin(const uint32_t loops);
size_t test_opaque(const size_t value);
void test_except_mark(void);

#define TEST_MAX_TAGS 128U

#define TEST_NO_CORE UINT32_MAX

/* Tags that already printed PASS, and ids that already printed DONE */
static bool test_passed[TEST_MAX_TAGS];
static bool test_finished[TEST_MAX_TAGS];

/* Core that called test_except_mark, TEST_NO_CORE before */
static volatile uint32_t test_except_core = TEST_NO_CORE;

#if defined(__rtems__)

#include <rtems.h>
#include <rtems/bspIo.h>

#include <sys/cpuset.h>

/* Vector of test interrupt 0 (see test_raise_irq) */
#if __RTEMS_MAJOR__ >= 6
#define TEST_IRQ_FIRST 61U
#else
#include <bsp.h>
#include <leon.h>
#define TEST_IRQ_FIRST 10U
#endif

/* Serialises the lines printed from different cores and interrupts */
RTEMS_INTERRUPT_LOCK_DEFINE(static, test_print_lock, "test print")

#define TEST_LOCK(ctx)   rtems_interrupt_lock_acquire(&test_print_lock, &(ctx))
#define TEST_UNLOCK(ctx) rtems_interrupt_lock_release(&test_print_lock, &(ctx))
#define TEST_CTX         rtems_interrupt_lock_context
#define TEST_PRINT       printk

uint32_t test_core(void) {
    return rtems_scheduler_get_processor();
}

void test_raise_irq(const uint32_t n) {

#if __RTEMS_MAJOR__ >= 6
    /* Zynq: vector 61 + n, the interrupts of the programmable logic, which
       nothing else raises. Setting it pending in the GIC distributor sends it
       to the processors it is routed to, as the line would. */
    (void)rtems_interrupt_raise(TEST_IRQ_FIRST + n);
#else
    /* LEON3, IRQMP: force line 10 + n on every processor. A processor takes
       it only if the line is unmasked there, and its acknowledge clears its
       own force bit. The bits left on the processors that did not take it are
       cleared afterwards (force clear field, bits 31:17), so that they cannot
       fire later. */
    const uint32_t bit = 1U << (TEST_IRQ_FIRST + n);
    const uint32_t cpus = rtems_scheduler_get_processor_maximum();
    for (uint32_t cpu = 0U; cpu < cpus; cpu = cpu + 1U) {
        LEON3_IrqCtrl_Regs->force[cpu] = bit;
    }
    test_spin(2000U);
    for (uint32_t cpu = 0U; cpu < cpus; cpu = cpu + 1U) {
        LEON3_IrqCtrl_Regs->force[cpu] = bit << 16;
    }
#endif

}

uint32_t test_processors(void) {
    return rtems_scheduler_get_processor_maximum();
}

bool test_partitioned_schedulers(void) {

    bool ok = true;

    for (uint32_t cpu = 0U; cpu < rtems_scheduler_get_processor_maximum();
         cpu = cpu + 1U) {

        rtems_id scheduler;
        cpu_set_t owned;

        if ((rtems_scheduler_ident_by_processor(cpu, &scheduler) != RTEMS_SUCCESSFUL)
            || (rtems_scheduler_get_processor_set(scheduler, sizeof(owned), &owned)
                != RTEMS_SUCCESSFUL)) {
            ok = false;
        } else if ((CPU_COUNT(&owned) != 1) || !CPU_ISSET((int)cpu, &owned)) {
            ok = false;
        }

    }

    return ok;

}

/* Kernel failures before the system_except handler exists (a missing core is
   one: RTEMS stops at boot) print nothing, so a test whose Makefile links with
   -Wl,--wrap=termina__except__kernel_failure gets them here first, as
   LOG 910 <source> and LOG 911 <code>. Weak, so that the other tests link
   without the wrap. */
void __real_termina__except__kernel_failure(const uint32_t source,
                                            const size_t code) __attribute__((weak));
void __wrap_termina__except__kernel_failure(const uint32_t source,
                                            const size_t code);

void __wrap_termina__except__kernel_failure(const uint32_t source,
                                            const size_t code) {

    printk("LOG 910 %u\nLOG 911 %u\n", (unsigned)source, (unsigned)code);

    __real_termina__except__kernel_failure(source, code);

}

#else /* POSIX */

#include <pthread.h>
#include <stdio.h>

static pthread_mutex_t test_print_mutex = PTHREAD_MUTEX_INITIALIZER;

#define TEST_CTX         int
#define TEST_LOCK(ctx)   do { (void)(ctx); pthread_mutex_lock(&test_print_mutex); } while (0)
#define TEST_UNLOCK(ctx) do { fflush(stdout); pthread_mutex_unlock(&test_print_mutex); } while (0)
#define TEST_PRINT       printf

uint32_t test_core(void) {
    return 0U;
}

void test_raise_irq(const uint32_t n) {
    (void)n;
}

uint32_t test_processors(void) {
    return 1U;
}

bool test_partitioned_schedulers(void) {
    return true;
}

#endif

static void test_result(const bool ok, const uint32_t tag,
                        const uint32_t expected, const uint32_t actual) {

    TEST_CTX ctx;

    TEST_LOCK(ctx);
    if (!ok) {
        TEST_PRINT("FAIL %u expected %u got %u\n", (unsigned)tag,
                   (unsigned)expected, (unsigned)actual);
    } else if ((tag < TEST_MAX_TAGS) && !test_passed[tag]) {
        test_passed[tag] = true;
        TEST_PRINT("PASS %u\n", (unsigned)tag);
    }
    TEST_UNLOCK(ctx);

}

void test_expect_core(const uint32_t kind, const uint32_t expected,
                      const uint32_t tag) {

    const uint32_t core = test_core();

    (void)kind;

    test_result(expected == core, tag, expected, core);

}

void test_check(const bool ok, const uint32_t tag) {
    test_result(ok, tag, 1U, ok ? 1U : 0U);
}

void test_log(const uint32_t tag, const uint32_t value) {

    TEST_CTX ctx;
    const uint32_t core = test_core();

    TEST_LOCK(ctx);
    if ((TEST_NO_CORE != test_except_core) && (core != test_except_core)) {
        TEST_PRINT("FAIL 999 core %u ran after the exception on core %u\n",
                   (unsigned)core, (unsigned)test_except_core);
    }
    TEST_PRINT("LOG %u %u\n", (unsigned)tag, (unsigned)value);
    TEST_UNLOCK(ctx);

}

void test_done(const uint32_t id) {

    TEST_CTX ctx;

    TEST_LOCK(ctx);
    if ((id < TEST_MAX_TAGS) && !test_finished[id]) {
        test_finished[id] = true;
        TEST_PRINT("DONE %u\n", (unsigned)id);
    }
    TEST_UNLOCK(ctx);

}

void test_spin(const uint32_t loops) {
    for (volatile uint32_t i = 0U; i < loops; i = i + 1U) {
    }
}

size_t test_opaque(const size_t value) {
    return value;
}

void test_except_mark(void) {

    TEST_CTX ctx;

    TEST_LOCK(ctx);
    test_except_core = test_core();
    TEST_PRINT("LOG 900 %u\n", (unsigned)test_except_core);
    TEST_UNLOCK(ctx);

}
