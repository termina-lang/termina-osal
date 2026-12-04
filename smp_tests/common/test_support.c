/*
 * Test helpers of the SMP tests, declared for Termina in common/test.fin.
 *
 * common/run_test.sh copies this file into the build folder of each test
 * (.work/build/<platform>), where the generated Makefile compiles it with the
 * application.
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
void test_note(const uint32_t tag, const uint32_t value);
void test_raise_irq(const uint32_t n);
uint32_t test_processors(void);
bool test_partitioned_schedulers(void);
void test_spin(const uint32_t loops);
size_t test_opaque(const size_t value);
void test_except_mark(void);
void test_bench_mutex(const uint32_t mutex_id, const uint32_t ceiling,
                      const uint32_t loops, const uint32_t tag);
void test_fatal_raise(void);
void test_fatal_peer(void);
void test_fatal_handler(void);

static void test_result(const bool ok, const uint32_t tag,
                        const uint32_t expected, const uint32_t actual);

#if defined(__rtems__) && defined(TEST_TRACE)
static void test_trace_summary(void);
#endif

#define TEST_MAX_TAGS 128U

#define TEST_NO_CORE UINT32_MAX

/* TEST_KIND_TIMER of test.fin */
#define TEST_KIND_TIMER 2U

/* Tags that already printed PASS, and ids that already printed DONE */
static bool test_passed[TEST_MAX_TAGS];
static bool test_finished[TEST_MAX_TAGS];

/* Core that called test_except_mark, TEST_NO_CORE before */
static volatile uint32_t test_except_core = TEST_NO_CORE;

#if defined(__rtems__)

#include <rtems.h>
#include <rtems/bspIo.h>
#include <rtems/counter.h>

/* Options of the board support package (CLOCK_DRIVER_USE_ONLY_BOOT_PROCESSOR) */
#include <bspopts.h>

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
#if !defined(TEST_SILENT)
RTEMS_INTERRUPT_LOCK_DEFINE(static, test_print_lock, "test print")
#endif

#define TEST_LOCK(ctx)   rtems_interrupt_lock_acquire(&test_print_lock, &(ctx))
#define TEST_UNLOCK(ctx) rtems_interrupt_lock_release(&test_print_lock, &(ctx))
#define TEST_CTX         rtems_interrupt_lock_context
#define TEST_PRINT       printk

#if defined(TEST_NOTES)
/* With PRINT=1 the lines go to a ring that the idle threads print (see
   test_out below) */
#undef TEST_PRINT
#define TEST_PRINT       test_out
static void test_out(const char * const format, ...)
    __attribute__((format(printf, 1, 2)));
static void test_out_direct(void);
#endif

#if defined(TEST_SILENT)
/* MUTE=1 (./test.sh -m): the helpers print nothing and take no lock, so
   that stepping through the program meets no printing code */
#undef TEST_PRINT
#undef TEST_LOCK
#undef TEST_UNLOCK
#define TEST_PRINT(...)  ((void)0)
#define TEST_LOCK(ctx)   ((void)&(ctx))
#define TEST_UNLOCK(ctx) ((void)&(ctx))
#endif

#if defined(TEST_TRACE)

/*
 * Trace of the OSAL paths, built only by "run.sh -debug". run_test.sh then
 * compiles with -DTEST_TRACE and links with -Wl,--wrap=<function> for each
 * function below: the calls to it from other files of the build go first to
 * __wrap_<function>, which records a TRACE line and calls the real function
 * (__real_<function>). The OSAL itself does not change.
 *
 * A line:  TRACE t=<us since the first trace> c<core> <event> <details>
 *
 * Frequent events (locks) print only their first TEST_TRACE_BUDGET
 * occurrences on each core (TRACE_BUDGET=<n> run.sh -debug changes it); the
 * others always print. A lock that took longer than
 * TEST_TRACE_WAIT_NS to acquire also counts as a *_wait event (another core
 * or a lower priority held it). Each DONE line is followed by a summary of
 * the counts so far.
 *
 * Nothing is printed while an irq lock or a mutex is held, so that the trace
 * does not lengthen the critical sections it measures: the lock wrapper only
 * notes how long the acquisition took, and the unlock wrapper prints one line
 * for the pair once the lock is released. res_lock prints before the lock is
 * taken, res_unlock after it is released.
 */

#include <termina.h>
#include <termina/shared/exec.h>
#include <termina/shared/lock.h>
#include <termina/shared/mutex.h>
#include <termina/shared/task.h>
#include <termina/os/rtems/except.h>
#include <termina/os/rtems/exec.h>
#include <termina/os/rtems/core.h>
#include <termina/os/rtems/task.h>

#include <stdarg.h>
#include <stdio.h>

#ifndef TEST_TRACE_BUDGET
#define TEST_TRACE_BUDGET 10U
#endif

#ifndef TEST_TRACE_WAIT_NS
#define TEST_TRACE_WAIT_NS 10000U
#endif

typedef enum {
    TEST_TRACE_TASK_INIT,
    TEST_TRACE_CORE_RUN,
    TEST_TRACE_MUTEX_INIT,
    TEST_TRACE_IRQ_LOCK_INIT,
    TEST_TRACE_RES_LOCK,
    TEST_TRACE_RES_UNLOCK,
    TEST_TRACE_IRQ_LOCK,
    TEST_TRACE_IRQ_LOCK_WAIT,
    TEST_TRACE_MUTEX_LOCK,
    TEST_TRACE_MUTEX_LOCK_WAIT,
    TEST_TRACE_RAISE_IRQ,
    TEST_TRACE_QUIESCE,
    TEST_TRACE_PARK,
    TEST_TRACE_FATAL,
    TEST_TRACE_KERNEL_FAILURE,
    TEST_TRACE_EVENTS
} test_trace_event_t;

static const char * const test_trace_name[TEST_TRACE_EVENTS] = {
    "task_init", "core_run", "mutex_init", "irq_lock_init",
    "res_lock", "res_unlock", "irq_lock", "irq_lock_wait",
    "mutex_lock", "mutex_lock_wait", "raise_irq",
    "quiesce", "park", "fatal", "kernel_failure"
};

/* Events printed every time: initialization and fatal path */
static const bool test_trace_always[TEST_TRACE_EVENTS] = {
    true, true, true, true,
    false, false, false, false,
    false, false, false,
    true, true, true, true
};

static uint32_t test_trace_count[TEST_TRACE_EVENTS];
static uint32_t test_trace_printed[TEST_TRACE_EVENTS][CORES_NUM];
static uint32_t test_trace_max_ns[TEST_TRACE_EVENTS];
static bool test_trace_started = false;
static rtems_counter_ticks test_trace_t0;

static uint32_t test_trace_ns(const rtems_counter_ticks from,
                              const rtems_counter_ticks to) {
    return (uint32_t)rtems_counter_ticks_to_nanoseconds(
        rtems_counter_difference(to, from));
}

static void test_trace(const test_trace_event_t event, const uint32_t ns,
                       const char * const format, ...) {

    TEST_CTX ctx;
    const rtems_counter_ticks now = rtems_counter_read();
    const uint32_t core = rtems_scheduler_get_processor();

    TEST_LOCK(ctx);
    if (!test_trace_started) {
        test_trace_started = true;
        test_trace_t0 = now;
    }
    test_trace_count[event] = test_trace_count[event] + 1U;
    if (ns > test_trace_max_ns[event]) {
        test_trace_max_ns[event] = ns;
    }
    if (test_trace_always[event] || (test_trace_printed[event][core] < TEST_TRACE_BUDGET)) {
        va_list args;
        test_trace_printed[event][core] = test_trace_printed[event][core] + 1U;
#if defined(TEST_NOTES)
        // One line into the ring of PRINT=1
        char details[96];
        va_start(args, format);
        (void)vsnprintf(details, sizeof(details), format, args);
        va_end(args);
        TEST_PRINT("TRACE t=%u c%u %s %s\n", (unsigned)(test_trace_ns(test_trace_t0, now) / 1000U),
                   (unsigned)core, test_trace_name[event], details);
#else
        printk("TRACE t=%u c%u %s ", (unsigned)(test_trace_ns(test_trace_t0, now) / 1000U),
               (unsigned)core, test_trace_name[event]);
        va_start(args, format);
        (void)vprintk(format, args);
        va_end(args);
        printk("\n");
#endif
    }
    TEST_UNLOCK(ctx);

}

static void test_trace_summary(void) {

    TEST_CTX ctx;

    TEST_LOCK(ctx);
    for (uint32_t e = 0U; e < (uint32_t)TEST_TRACE_EVENTS; e = e + 1U) {
        if (test_trace_count[e] != 0U) {
            uint32_t printed = 0U;
            for (uint32_t c = 0U; c < CORES_NUM; c = c + 1U) {
                printed = printed + test_trace_printed[e][c];
            }
            TEST_PRINT("TRACE summary %s count=%u printed=%u max_ns=%u\n",
                   test_trace_name[e], (unsigned)test_trace_count[e],
                   (unsigned)printed, (unsigned)test_trace_max_ns[e]);
        }
    }
    TEST_UNLOCK(ctx);

}

static const char * test_trace_status(const termina__error_code_t status) {
    return (termina__error__none == status) ? "ok" : "error";
}

#endif /* TEST_TRACE */

uint32_t test_core(void) {
    return rtems_scheduler_get_processor();
}

void test_raise_irq(const uint32_t n) {

#if defined(TEST_TRACE)
    test_trace(TEST_TRACE_RAISE_IRQ, 0U, "test interrupt %u (vector %u)", (unsigned)n,
               (unsigned)(TEST_IRQ_FIRST + n));
#endif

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

#if defined(TEST_NOTES)
    // The system ends: no idle thread will print the ring anymore
    test_out_direct();
#endif
#if !defined(TEST_SILENT)
    printk("LOG 910 %u\nLOG 911 %u\n", (unsigned)source, (unsigned)code);
#endif
#if defined(TEST_TRACE)
    test_trace(TEST_TRACE_KERNEL_FAILURE, 0U, "source=%u code=%u", (unsigned)source, (unsigned)code);
#endif

    __real_termina__except__kernel_failure(source, code);

}

#if defined(TEST_TRACE)

/* Acquisition time of each lock held, per core, printed at its release */
static uint32_t test_trace_irq_wait_ns[CORES_NUM][TERMINA__SHARED__IRQ_LOCK_TABLE_SIZE];
static uint32_t test_trace_mutex_wait_ns[CORES_NUM][TERMINA__SHARED__MUTEX_TABLE_SIZE];

/* Prototypes of the wrappers and of the real functions they call */
void __wrap_termina__os__task__init(const termina__id_t task_id,
                                    termina__error_code_t * const status);
void __real_termina__os__task__init(const termina__id_t task_id,
                                    termina__error_code_t * const status);
void __wrap_termina__os__mutex__init(const termina__id_t mutex_id,
                                     termina__error_code_t * const status);
void __real_termina__os__mutex__init(const termina__id_t mutex_id,
                                     termina__error_code_t * const status);
void __wrap_termina__os__irq_lock__init(const termina__id_t lock_id,
                                        termina__error_code_t * const status);
void __real_termina__os__irq_lock__init(const termina__id_t lock_id,
                                        termina__error_code_t * const status);
termina__lock_t __wrap_termina__resource__lock(const termina__active_entity_t * const owner,
                                               const termina__resource_lock_type_t * const lock_type);
termina__lock_t __real_termina__resource__lock(const termina__active_entity_t * const owner,
                                               const termina__resource_lock_type_t * const lock_type);
void __wrap_termina__resource__unlock(const termina__active_entity_t * const owner,
                                      const termina__resource_lock_type_t * const lock_type,
                                      const termina__lock_t lock);
void __real_termina__resource__unlock(const termina__active_entity_t * const owner,
                                      const termina__resource_lock_type_t * const lock_type,
                                      const termina__lock_t lock);
termina__lock_t __wrap_termina__os__irq_lock(const termina__id_t lock_id);
termina__lock_t __real_termina__os__irq_lock(const termina__id_t lock_id);
void __wrap_termina__os__irq_unlock(const termina__id_t lock_id, const termina__lock_t level);
void __real_termina__os__irq_unlock(const termina__id_t lock_id, const termina__lock_t level);
void __wrap_termina__os__mutex__lock(const termina__id_t mutex_id,
                                     termina__error_code_t * const status);
void __real_termina__os__mutex__lock(const termina__id_t mutex_id,
                                     termina__error_code_t * const status);
#if defined(TEST_CEILINGS)
static void test_ceilings_check(const termina__id_t mutex_id,
                                const termina__error_code_t * const status);
#endif
void __wrap_termina__os__mutex__unlock(const termina__id_t mutex_id,
                                       termina__error_code_t * const status);
void __real_termina__os__mutex__unlock(const termina__id_t mutex_id,
                                       termina__error_code_t * const status);
void __wrap_termina__os__exec__quiesce(void);
void __real_termina__os__exec__quiesce(void);
void __wrap_termina__rtems__except__fatal_extension(rtems_fatal_source source,
                                                    bool always_set_to_false,
                                                    rtems_fatal_code code);
void __real_termina__rtems__except__fatal_extension(rtems_fatal_source source,
                                                    bool always_set_to_false,
                                                    rtems_fatal_code code);
#if defined(RTEMS_SMP)
void __wrap_termina__rtems__core__run(const termina__core_t core,
                                      const termina__rtems__core__fn_t fn,
                                      void * const arg,
                                      termina__error_code_t * const status);
void __real_termina__rtems__core__run(const termina__core_t core,
                                      const termina__rtems__core__fn_t fn,
                                      void * const arg,
                                      termina__error_code_t * const status);
_Noreturn void __wrap_termina__rtems__exec__park(void);
_Noreturn void __real_termina__rtems__exec__park(void);
#endif

void __wrap_termina__os__task__init(const termina__id_t task_id,
                                    termina__error_code_t * const status) {
    const termina__shared__task_t * const task = termina__shared__task__get_task(task_id);
#if defined(TEST_FATAL_CASE) && (TEST_FATAL_CASE == 9)
    // smp_fatal: the initialization fails, so main.c ends the system
    *status = termina__error__os_failure;
    return;
#endif
    __real_termina__os__task__init(task_id, status);
    test_trace(TEST_TRACE_TASK_INIT, 0U, "id=%u core=%u prio=%u -> %s",
               (unsigned)task_id, (unsigned)task->core, (unsigned)task->priority,
               test_trace_status(*status));
}

void __wrap_termina__os__mutex__init(const termina__id_t mutex_id,
                                     termina__error_code_t * const status) {
    const termina__shared__mutex_t * const mutex = termina__shared__mutex__get_mutex(mutex_id);
    __real_termina__os__mutex__init(mutex_id, status);
    if (MutexProtocol__MrsP == mutex->protocol._variant) {
        test_trace(TEST_TRACE_MUTEX_INIT, 0U, "id=%u MrsP ceiling[0]=%u ceiling[last]=%u -> %s",
                   (unsigned)mutex_id, (unsigned)mutex->protocol.MrsP._0[0],
                   (unsigned)mutex->protocol.MrsP._0[CORES_NUM - 1U],
                   test_trace_status(*status));
    } else {
        test_trace(TEST_TRACE_MUTEX_INIT, 0U, "id=%u Ceiling core=%u ceiling=%u -> %s",
                   (unsigned)mutex_id, (unsigned)mutex->core,
                   (unsigned)mutex->protocol.Ceiling._0, test_trace_status(*status));
    }
}

void __wrap_termina__os__irq_lock__init(const termina__id_t lock_id,
                                        termina__error_code_t * const status) {
    __real_termina__os__irq_lock__init(lock_id, status);
    test_trace(TEST_TRACE_IRQ_LOCK_INIT, 0U, "id=%u -> %s", (unsigned)lock_id,
               test_trace_status(*status));
}

static void test_trace_resource(const test_trace_event_t event,
                                const termina__active_entity_t * const owner,
                                const termina__resource_lock_type_t * const lock_type) {
    const bool task = (termina__active_entity__task == owner->type);
    const unsigned owner_id = (unsigned)(task ? owner->task.task_id : owner->handler.handler_id);
    if (termina__resource_lock_type__irq == lock_type->type) {
        test_trace(event, 0U, "%s=%u irq_lock=%u", task ? "task" : "handler", owner_id,
                   (unsigned)lock_type->irq.lock_id);
    } else if (termina__resource_lock_type__mutex == lock_type->type) {
        test_trace(event, 0U, "%s=%u mutex=%u", task ? "task" : "handler", owner_id,
                   (unsigned)lock_type->mutex.mutex_id);
    } else {
        test_trace(event, 0U, "%s=%u no lock", task ? "task" : "handler", owner_id);
    }
}

termina__lock_t __wrap_termina__resource__lock(const termina__active_entity_t * const owner,
                                               const termina__resource_lock_type_t * const lock_type) {
    test_trace_resource(TEST_TRACE_RES_LOCK, owner, lock_type);
    return __real_termina__resource__lock(owner, lock_type);
}

void __wrap_termina__resource__unlock(const termina__active_entity_t * const owner,
                                      const termina__resource_lock_type_t * const lock_type,
                                      const termina__lock_t lock) {
    __real_termina__resource__unlock(owner, lock_type, lock);
    test_trace_resource(TEST_TRACE_RES_UNLOCK, owner, lock_type);
}

termina__lock_t __wrap_termina__os__irq_lock(const termina__id_t lock_id) {
    const rtems_counter_ticks start = rtems_counter_read();
    const termina__lock_t level = __real_termina__os__irq_lock(lock_id);
    // Interrupts are disabled while the lock is held: the core cannot change
    test_trace_irq_wait_ns[rtems_scheduler_get_processor()][lock_id] =
        test_trace_ns(start, rtems_counter_read());
    return level;
}

void __wrap_termina__os__irq_unlock(const termina__id_t lock_id, const termina__lock_t level) {
    const uint32_t core = rtems_scheduler_get_processor();
    const uint32_t ns = test_trace_irq_wait_ns[core][lock_id];
    __real_termina__os__irq_unlock(lock_id, level);
    test_trace(TEST_TRACE_IRQ_LOCK, ns, "id=%u acquired after %u ns, released",
               (unsigned)lock_id, (unsigned)ns);
    if (ns > TEST_TRACE_WAIT_NS) {
        test_trace(TEST_TRACE_IRQ_LOCK_WAIT, ns, "id=%u waited %u ns", (unsigned)lock_id, (unsigned)ns);
    }
}

void __wrap_termina__os__mutex__lock(const termina__id_t mutex_id,
                                     termina__error_code_t * const status) {
    const rtems_counter_ticks start = rtems_counter_read();
    __real_termina__os__mutex__lock(mutex_id, status);
    const uint32_t ns = test_trace_ns(start, rtems_counter_read());
#if defined(TEST_CEILINGS)
    test_ceilings_check(mutex_id, status);
#endif
    if (termina__error__none == *status) {
        // A task keeps its core (partitioned scheduling) while it holds it
        test_trace_mutex_wait_ns[rtems_scheduler_get_processor()][mutex_id] = ns;
    } else {
        test_trace(TEST_TRACE_MUTEX_LOCK, ns, "id=%u failed after %u ns", (unsigned)mutex_id,
                   (unsigned)ns);
    }
}

void __wrap_termina__os__mutex__unlock(const termina__id_t mutex_id,
                                       termina__error_code_t * const status) {
    const uint32_t core = rtems_scheduler_get_processor();
    const uint32_t ns = test_trace_mutex_wait_ns[core][mutex_id];
    __real_termina__os__mutex__unlock(mutex_id, status);
    test_trace(TEST_TRACE_MUTEX_LOCK, ns, "id=%u acquired after %u ns, released -> %s",
               (unsigned)mutex_id, (unsigned)ns, test_trace_status(*status));
    if (ns > TEST_TRACE_WAIT_NS) {
        test_trace(TEST_TRACE_MUTEX_LOCK_WAIT, ns, "id=%u waited %u ns", (unsigned)mutex_id, (unsigned)ns);
    }
}

void __wrap_termina__os__exec__quiesce(void) {
#if defined(TEST_NOTES)
    // The exception path: the lines in the ring first, then at once, so
    // that the lines of the cores that park print before the end
    test_out_direct();
#endif
    test_trace(TEST_TRACE_QUIESCE, 0U, "enter");
    __real_termina__os__exec__quiesce();
    // Only the core that owns the quiesce gets here; the others park
    test_trace(TEST_TRACE_QUIESCE, 0U, "this core runs alone");
}

void __wrap_termina__rtems__except__fatal_extension(rtems_fatal_source source,
                                                    bool always_set_to_false,
                                                    rtems_fatal_code code) {
#if defined(TEST_NOTES)
    test_out_direct();
#endif
#if defined(TEST_FATAL_CASE)
    // smp_fatal: the prints below take milliseconds on a real UART, and RTEMS 5
    // enters here with interrupts on: a timer would raise another exception
    // before the fatal extension starts
    rtems_interrupt_level level;
    rtems_interrupt_local_disable(level);
    (void)level;
    // Nothing from the cores that stop, it would mix with the print
    // of the BSP that the test checks
    if (RTEMS_FATAL_SOURCE_SMP != source)
#endif
    {
        test_trace(TEST_TRACE_FATAL, 0U, "source=%u code=%u", (unsigned)source, (unsigned)code);
    }
    // smp_fatal: what each pass gets, the last one is what the BSP gets
    if (RTEMS_FATAL_SOURCE_SMP != source) {
        static uint32_t passes;
        TEST_CTX ctx;
        // Both cores get here at once in the cases with two failures
        TEST_LOCK(ctx);
        passes = passes + 1U;
        printk("LOG 920 %u\nLOG 921 %u\nLOG 922 %u\n", (unsigned)source,
               (unsigned)code, (unsigned)passes);
        TEST_UNLOCK(ctx);
    }
    __real_termina__rtems__except__fatal_extension(source, always_set_to_false, code);
}

#if defined(RTEMS_SMP)

void __wrap_termina__rtems__core__run(const termina__core_t core,
                                      const termina__rtems__core__fn_t fn,
                                      void * const arg,
                                      termina__error_code_t * const status) {
    const rtems_counter_ticks start = rtems_counter_read();
    __real_termina__rtems__core__run(core, fn, arg, status);
    const uint32_t ns = test_trace_ns(start, rtems_counter_read());
    test_trace(TEST_TRACE_CORE_RUN, ns, "on core %u, %u ns -> %s", (unsigned)core,
               (unsigned)ns, test_trace_status(*status));
}

_Noreturn void __wrap_termina__rtems__exec__park(void) {
#if !defined(TEST_FATAL_CASE) || (TEST_FATAL_CASE != 11)
    // Not in an exit of smp_fatal: nothing quiesces it, and the print would mix
    // with the one of the BSP that the test checks
    test_trace(TEST_TRACE_PARK, 0U, "shut down by the quiesce of another core");
#endif
    __real_termina__rtems__exec__park();
}

#endif

#endif /* TEST_TRACE */

#include <termina/shared/mutex.h>

#ifndef TEST_BENCH_ROUNDS
#define TEST_BENCH_ROUNDS 5U
#endif

/* Mutex id, ceiling, lock/unlock pairs per round and tag: see test.fin */
void test_bench_mutex(const uint32_t mutex_id, const uint32_t ceiling,
                      const uint32_t loops, const uint32_t tag) {

    termina__error_code_t status = termina__error__none;
    rtems_id scheduler;
    rtems_task_priority base = 0U;
    rtems_task_priority held = 0U;
    rtems_task_priority after = 0U;
    uint32_t min_ns = UINT32_MAX;
    uint64_t sum_ns = 0U;
    bool ok = (rtems_task_get_scheduler(RTEMS_SELF, &scheduler) == RTEMS_SUCCESSFUL)
              && (rtems_task_get_priority(RTEMS_SELF, scheduler, &base) == RTEMS_SUCCESSFUL);

    /* The holder runs at the ceiling on its own core, and back at its
       priority after the release */
    termina__os__mutex__lock(mutex_id, &status);
    ok = ok && (termina__error__none == status)
         && (rtems_task_get_priority(RTEMS_SELF, scheduler, &held) == RTEMS_SUCCESSFUL);
    termina__os__mutex__unlock(mutex_id, &status);
    ok = ok && (termina__error__none == status)
         && (rtems_task_get_priority(RTEMS_SELF, scheduler, &after) == RTEMS_SUCCESSFUL)
         && (ceiling == held) && (base == after);

    /* The mean time of one pair in each round; a round with a clock tick in
       it is slower, so the minimum is the cost of the pair alone */
    for (uint32_t r = 0U; ok && (r < TEST_BENCH_ROUNDS); r = r + 1U) {
        const rtems_counter_ticks start = rtems_counter_read();
        for (uint32_t i = 0U; ok && (i < loops); i = i + 1U) {
            termina__os__mutex__lock(mutex_id, &status);
            ok = (termina__error__none == status);
            termina__os__mutex__unlock(mutex_id, &status);
            ok = ok && (termina__error__none == status);
        }
        const uint32_t ns = (uint32_t)(rtems_counter_ticks_to_nanoseconds(
            rtems_counter_difference(rtems_counter_read(), start)) / loops);
        min_ns = (ns < min_ns) ? ns : min_ns;
        sum_ns = sum_ns + ns;
    }

    if (ok) {
        TEST_CTX ctx;
        TEST_LOCK(ctx);
        TEST_PRINT("BENCH %u core=%u mutex=%u lock+unlock min=%u ns mean=%u ns (%u x %u pairs)\n",
               (unsigned)tag, (unsigned)rtems_scheduler_get_processor(), (unsigned)mutex_id,
               (unsigned)min_ns, (unsigned)(sum_ns / TEST_BENCH_ROUNDS),
               (unsigned)TEST_BENCH_ROUNDS, (unsigned)loops);
        TEST_UNLOCK(ctx);
    }

    test_result(ok, tag, ceiling, held);

}

#else /* POSIX */

#include <pthread.h>
#include <stdio.h>

static pthread_mutex_t test_print_mutex = PTHREAD_MUTEX_INITIALIZER;

#define TEST_CTX         int
#define TEST_LOCK(ctx)   do { (void)(ctx); pthread_mutex_lock(&test_print_mutex); } while (0)
#define TEST_UNLOCK(ctx) do { fflush(stdout); pthread_mutex_unlock(&test_print_mutex); } while (0)
#define TEST_PRINT       printf

#if defined(TEST_SILENT)
/* MUTE=1 (./test.sh -m): the helpers print nothing and take no lock, so
   that stepping through the program meets no printing code */
#undef TEST_PRINT
#undef TEST_LOCK
#undef TEST_UNLOCK
#define TEST_PRINT(...)  ((void)0)
#define TEST_LOCK(ctx)   ((void)&(ctx))
#define TEST_UNLOCK(ctx) ((void)&(ctx))
#endif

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

void test_bench_mutex(const uint32_t mutex_id, const uint32_t ceiling,
                      const uint32_t loops, const uint32_t tag) {
    (void)mutex_id;
    (void)ceiling;
    (void)loops;
    (void)tag;
}

#endif

static void test_result(const bool ok, const uint32_t tag,
                        const uint32_t expected, const uint32_t actual) {

#if defined(TEST_SILENT)
    (void)ok;
    (void)tag;
    (void)expected;
    (void)actual;
    return;
#endif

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

#if defined(TEST_SILENT)
    (void)kind;
    (void)expected;
    (void)tag;
    return;
#endif


    const uint32_t core = test_core();
    uint32_t where = expected;

#if defined(__rtems__) && defined(CLOCK_DRIVER_USE_ONLY_BOOT_PROCESSOR)
    /* The QEMU BSP of the Zynq ticks only on the boot processor, which runs
       the timers of every core from its own tick (clockimpl.h): a timer
       expires there, whatever core it belongs to */
    if (TEST_KIND_TIMER == kind) {
        where = 0U;
    }
#else
    (void)kind;
#endif

    test_result(where == core, tag, where, core);

}

void test_check(const bool ok, const uint32_t tag) {

#if defined(TEST_SILENT)
    (void)ok;
    (void)tag;
    return;
#endif

    test_result(ok, tag, 1U, ok ? 1U : 0U);
}

void test_log(const uint32_t tag, const uint32_t value) {

#if defined(TEST_SILENT)
    (void)tag;
    (void)value;
    return;
#endif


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

#if defined(TEST_SILENT)
    (void)id;
    return;
#endif


    TEST_CTX ctx;
    bool first = false;

    TEST_LOCK(ctx);
    if ((id < TEST_MAX_TAGS) && !test_finished[id]) {
        test_finished[id] = true;
        first = true;
        TEST_PRINT("DONE %u\n", (unsigned)id);
    }
    TEST_UNLOCK(ctx);

#if defined(__rtems__) && defined(TEST_TRACE)
    if (first) {
        test_trace_summary();
    }
#else
    (void)first;
#endif

}

/*
 * Notes of key moments, built only with PRINT=1 (run_test.sh compiles with
 * -DTEST_NOTES). A note is a short line, NOTE <tag> <value> c<core> t=<ms>ms;
 * each tag notes only its first TEST_NOTE_BUDGET calls. What each line means
 * is in the prints.txt of the test, attached after the run.
 *
 * On RTEMS, with PRINT=1, every line of the helpers (PASS, LOG, DONE, NOTE,
 * TRACE) only goes to a ring, which costs a short interrupt lock and a
 * formatting; the idle thread of each core prints the ring (run_test.sh wraps
 * the idle body of the BSP). So no task or handler waits for the UART, whose
 * lines take milliseconds on the board, and the order of the lines is kept.
 * Once the exception handling starts (test_except_mark, the quiesce, the
 * fatal extension) the other cores stop running idle: the ring is emptied
 * and the lines are printed at once from then on.
 */
#if defined(TEST_NOTES)

#ifndef TEST_NOTE_BUDGET
#define TEST_NOTE_BUDGET 3U
#endif

static uint32_t test_note_count[TEST_MAX_TAGS];

#if defined(__rtems__)

#include <stdarg.h>
#include <stdatomic.h>
#include <stdio.h>
#include <string.h>

#define TEST_OUT_LINES 256U
#define TEST_OUT_WIDTH 128U

RTEMS_INTERRUPT_LOCK_DEFINE(static, test_out_lock, "test out")

static char test_out_ring[TEST_OUT_LINES][TEST_OUT_WIDTH];
static uint32_t test_out_in;
static uint32_t test_out_out;
static uint32_t test_out_lost;
static volatile bool test_out_now;
/* An idle thread is printing a line: if the quiesce stops its core there,
   the line stays unfinished */
static volatile bool test_out_mid_line;

/* Only one core prints at a time, so the lines keep their order */
static atomic_flag test_out_printing = ATOMIC_FLAG_INIT;

static uint32_t test_now_ms(void) {
    return (uint32_t)(rtems_clock_get_uptime_nanoseconds() / 1000000U);
}

static void test_out(const char * const format, ...) {

    char line[TEST_OUT_WIDTH];
    rtems_interrupt_lock_context ctx;
    va_list args;

    va_start(args, format);
    (void)vsnprintf(line, sizeof(line), format, args);
    va_end(args);

    if (test_out_now) {
        printk("%s", line);
        return;
    }

    rtems_interrupt_lock_acquire(&test_out_lock, &ctx);
    if ((test_out_in - test_out_out) < TEST_OUT_LINES) {
        (void)memcpy(test_out_ring[test_out_in % TEST_OUT_LINES], line, sizeof(line));
        test_out_in = test_out_in + 1U;
    } else {
        test_out_lost = test_out_lost + 1U;
    }
    rtems_interrupt_lock_release(&test_out_lock, &ctx);

}

/* Prints the oldest line of the ring; false when there was none, or another
   core is printing */
static bool test_out_flush_one(void) {

    char line[TEST_OUT_WIDTH];
    rtems_interrupt_lock_context ctx;
    uint32_t lost;
    bool found = false;

    if (test_out_now || atomic_flag_test_and_set(&test_out_printing)) {
        return false;
    }

    rtems_interrupt_lock_acquire(&test_out_lock, &ctx);
    lost = test_out_lost;
    test_out_lost = 0U;
    if (test_out_out != test_out_in) {
        (void)memcpy(line, test_out_ring[test_out_out % TEST_OUT_LINES], sizeof(line));
        test_out_out = test_out_out + 1U;
        found = true;
    }
    rtems_interrupt_lock_release(&test_out_lock, &ctx);

    test_out_mid_line = true;
    if (lost != 0U) {
        printk("LOST %u lines: the ring was full\n", (unsigned)lost);
    }
    if (found) {
        printk("%s", line);
    }
    test_out_mid_line = false;

    atomic_flag_clear(&test_out_printing);

    return found;

}

/* From now on every line prints at once, after the ones in the ring. Called
   on the exception path, where the other cores stop: one of them may stop
   while printing, holding test_out_printing, so the ring is emptied here
   without it */
static void test_out_direct(void) {

    char line[TEST_OUT_WIDTH];
    rtems_interrupt_lock_context ctx;
    bool found = true;

    test_out_now = true;

    /* A line in progress on another core ends within milliseconds; one that
       a stopped core left half printed never does */
    const rtems_counter_ticks start = rtems_counter_read();
    while (test_out_mid_line
           && (rtems_counter_ticks_to_nanoseconds(
                   rtems_counter_difference(rtems_counter_read(), start)) < 50000000U)) {
    }
    if (test_out_mid_line) {
        printk("\n");
    }

    while (found) {
        found = false;
        rtems_interrupt_lock_acquire(&test_out_lock, &ctx);
        if (test_out_out != test_out_in) {
            (void)memcpy(line, test_out_ring[test_out_out % TEST_OUT_LINES], sizeof(line));
            test_out_out = test_out_out + 1U;
            found = true;
        }
        rtems_interrupt_lock_release(&test_out_lock, &ctx);
        if (found) {
            printk("%s", line);
        }
    }

}

/* The idle body of every core: prints the ring, and otherwise sleeps until
   the next interrupt, as the idle body of the BSP does */
#if __RTEMS_MAJOR__ >= 6
void *__wrap__CPU_Thread_Idle_body(uintptr_t ignored);
void *__wrap__CPU_Thread_Idle_body(uintptr_t ignored) {
    (void)ignored;
    for (;;) {
        if (!test_out_flush_one()) {
            __asm__ volatile ("wfi");
        }
    }
}
#else
void *__wrap_bsp_idle_thread(uintptr_t ignored);
void *__wrap_bsp_idle_thread(uintptr_t ignored) {
    (void)ignored;
    for (;;) {
        if (!test_out_flush_one()) {
            /* LEON3 power-down until an interrupt, followed by the load the
               idle body of the BSP does (bspidle.S) */
            __asm__ volatile ("mov %%g0, %%asr19\n\t"
                              "lda [%0] 0x1c, %%g0"
                              : : "r" (0xfffffff0U) : "memory");
        }
    }
}
#endif

#else /* POSIX: printed at once, its timing does not matter */

#include <time.h>

static uint32_t test_now_ms(void) {
    struct timespec now;
    (void)clock_gettime(CLOCK_MONOTONIC, &now);
    return (uint32_t)(((uint64_t)now.tv_sec * 1000U) + ((uint64_t)now.tv_nsec / 1000000U));
}

#endif

#endif

void test_note(const uint32_t tag, const uint32_t value) {

#if defined(TEST_SILENT)
    (void)tag;
    (void)value;
    return;
#endif


#if defined(TEST_NOTES)
    TEST_CTX ctx;
    const uint32_t core = test_core();
    const uint32_t now = test_now_ms();

    TEST_LOCK(ctx);
    if ((tag < TEST_MAX_TAGS) && (test_note_count[tag] < TEST_NOTE_BUDGET)) {
        test_note_count[tag] = test_note_count[tag] + 1U;
        TEST_PRINT("NOTE %u %u c%u t=%ums\n", (unsigned)tag, (unsigned)value,
                   (unsigned)core, (unsigned)now);
    }
    TEST_UNLOCK(ctx);
#else
    (void)tag;
    (void)value;
#endif

}

void test_spin(const uint32_t loops) {
    for (volatile uint32_t i = 0U; i < loops; i = i + 1U) {
    }
}

size_t test_opaque(const size_t value) {
    return value;
}

void test_except_mark(void) {

#if defined(TEST_SILENT)
    return;
#endif


    TEST_CTX ctx;

#if defined(__rtems__) && defined(TEST_NOTES)
    /* The lines before the exception first; the others stop running idle */
    test_out_direct();
#endif

    TEST_LOCK(ctx);
    test_except_core = test_core();
    TEST_PRINT("LOG 900 %u\n", (unsigned)test_except_core);
    TEST_UNLOCK(ctx);

}

#if defined(__rtems__)

/*
 * smp_fatal: the ways the system ends, TEST_FATAL_CASE in smp_fatal/run.sh.
 */

#include <termina.h>
#include <termina/shared/except.h>
#include <termina/os/rtems/except.h>

#include <rtems/score/percpu.h>

#ifndef TEST_FATAL_CASE
#define TEST_FATAL_CASE 0
#endif

/* The two cores of the cases with two failures */
static volatile bool test_fatal_peer_ready = false;
static volatile bool test_fatal_go = false;

static void test_fatal_trap(void) {
#if defined(__sparc__)
    __asm__ __volatile__ ("unimp 0");
#else
    __asm__ __volatile__ ("udf #0");
#endif
}

static void test_fatal_case(void) {

    const bool first_core = (0U == test_core());

    switch (TEST_FATAL_CASE) {
    case 2:
        test_fatal_trap();
        break;
    case 3:
        rtems_fatal(INTERNAL_ERROR_CORE, INTERNAL_ERROR_THREAD_EXITTED);
        break;
    case 4:
        termina__rtems__except__stack_overflow(_Thread_Get_executing(), false);
        break;
    case 6:
        // No handler registered
        system_except.connection.handler_action = NULL;
        termina__except__division_by_zero(0U);
        break;
    case 7:
        if (first_core) {
            termina__except__division_by_zero(0U);
        } else {
            termina__except__arithmetic_overflow(0U);
        }
        break;
    case 8:
        rtems_fatal(INTERNAL_ERROR_CORE,
                    first_core ? INTERNAL_ERROR_THREAD_EXITTED : INTERNAL_ERROR_INVALID_NODE);
        break;
    case 11: {
        // With its interrupts on, an RTEMS 5 core still takes them while the
        // BSP waits, and a timer of this test would raise an exception
        rtems_interrupt_level level;
        rtems_interrupt_local_disable(level);
        (void)level;
        rtems_fatal(RTEMS_FATAL_SOURCE_EXIT, 3U);
        break;
    }
    default:
        termina__except__division_by_zero(0U);
        break;
    }

}

void test_fatal_raise(void) {

    if ((7 == TEST_FATAL_CASE) || (8 == TEST_FATAL_CASE)) {
        while (!test_fatal_peer_ready) {
        }
        test_fatal_go = true;
    }

    test_fatal_case();

}

void test_fatal_peer(void) {

    // Nothing quiesces this case, so core 1 must not print over the BSP
    if (11 == TEST_FATAL_CASE) {
        for (;;) {
        }
    }

    if ((7 == TEST_FATAL_CASE) || (8 == TEST_FATAL_CASE)) {
        test_fatal_peer_ready = true;
        while (!test_fatal_go) {
        }
        test_fatal_case();
    }

}

void test_fatal_handler(void) {

    static uint32_t runs;

    runs = runs + 1U;
    test_check(1U == runs, 52U);

    // A failure of the handler itself
    if (5 == TEST_FATAL_CASE) {
        test_fatal_trap();
    }

}

#else

void test_fatal_raise(void) {
}

void test_fatal_peer(void) {
}

void test_fatal_handler(void) {
}

#endif

#if defined(__rtems__) && defined(TEST_START)

/*
 * smp_start: when and where each task begins. A task begins with its first
 * receive on its event queue, before any action, so the wrap of
 * termina__msg_queue__recv notes the first one of each task. Once every task
 * began:
 *   PASS 61 + n   on core n, the first task to begin is the one of highest
 *                 priority there (61, 62, ... up to the number of cores)
 *   BENCH 70      for each core but 0, when its first task began, from the
 *                 first task of core 0
 *   DONE 9
 */

#include <termina/shared/task.h>
#include <termina/os/rtems/task.h>

#include <stdatomic.h>

#define TEST_START_TASKS TERMINA__APP_CONFIG__TASKS
#define TEST_START_CORES CORES_NUM

void __real_termina__msg_queue__recv(const termina__id_t msg_queue_id,
                                     void * const element,
                                     termina__error_code_t * const status);
void __wrap_termina__msg_queue__recv(const termina__id_t msg_queue_id,
                                     void * const element,
                                     termina__error_code_t * const status);

static atomic_bool test_start_begun[TEST_START_TASKS];
static atomic_uint test_start_slots;
static atomic_uint test_start_filled;

/* The tasks in the order they began */
static termina__id_t test_start_task[TEST_START_TASKS];
static uint32_t test_start_core[TEST_START_TASKS];
static rtems_counter_ticks test_start_at[TEST_START_TASKS];

/* Nanoseconds from a to b, negative when b comes first */
static int64_t test_start_ns(const rtems_counter_ticks a, const rtems_counter_ticks b) {
    const uint64_t forward = rtems_counter_ticks_to_nanoseconds(rtems_counter_difference(b, a));
    const uint64_t backward = rtems_counter_ticks_to_nanoseconds(rtems_counter_difference(a, b));
    return (forward <= backward) ? (int64_t)forward : -(int64_t)backward;
}

static void test_start_report(void) {

    rtems_counter_ticks first_at[TEST_START_CORES];
    bool first_seen[TEST_START_CORES] = { false };

    for (uint32_t core = 0U; core < TEST_START_CORES; core++) {

        termina__task_prio_t best = TERMINA__TASK__MINIMUM_PRIORITY + 1U;
        termina__task_prio_t first = 0U;

        for (uint32_t n = 0U; n < TEST_START_TASKS; n++) {
            const termina__task_prio_t prio =
                termina__shared__task__get_priority(test_start_task[n]);
            if (test_start_core[n] == core) {
                if (!first_seen[core]) {
                    first_seen[core] = true;
                    first = prio;
                    first_at[core] = test_start_at[n];
                }
                if (prio < best) {
                    best = prio;
                }
            }
        }

        test_result(first_seen[core] && (first == best), 61U + core, best, first);

    }

    for (uint32_t core = 1U; core < TEST_START_CORES; core++) {
        if (first_seen[0] && first_seen[core]) {
            const int64_t gap = test_start_ns(first_at[0], first_at[core]);
            TEST_PRINT("BENCH 70 core %u begins %lld ns after core 0\n",
                       (unsigned)core, (long long)gap);
        }
    }

    test_done(9U);

}

void __wrap_termina__msg_queue__recv(const termina__id_t msg_queue_id,
                                     void * const element,
                                     termina__error_code_t * const status) {

    const rtems_counter_ticks now = rtems_counter_read();
    const termina__id_t task = termina__rtems__task__find_task(rtems_task_self());

    if ((task < TEST_START_TASKS) && !atomic_exchange(&test_start_begun[task], true)) {

        const unsigned slot = atomic_fetch_add(&test_start_slots, 1U);

        test_start_task[slot] = task;
        test_start_core[slot] = rtems_scheduler_get_processor();
        test_start_at[slot] = now;

        // The task that fills the last slot reports, once all are written
        if ((atomic_fetch_add(&test_start_filled, 1U) + 1U) == TEST_START_TASKS) {
            test_start_report();
        }

    }

    __real_termina__msg_queue__recv(msg_queue_id, element, status);

}

#endif

#if defined(__rtems__) && defined(TEST_CEILINGS)

/*
 * smp_mutex_4cores: the first mutex lock on each core checks that the holder
 * runs at the ceiling of that core (an MrsP mutex has one per core):
 *   PASS 40 + n   on core n
 * The generated code locks through termina__resource__lock, so the check
 * wraps termina__os__mutex__lock: with the trace, inside its wrap.
 */

#include <termina/shared/mutex.h>

#include <stdatomic.h>

static atomic_bool test_ceilings_checked[CORES_NUM];

static void test_ceilings_check(const termina__id_t mutex_id,
                                const termina__error_code_t * const status) {

    const uint32_t core = rtems_scheduler_get_processor();

    if ((termina__error__none == *status)
        && !atomic_exchange(&test_ceilings_checked[core], true)) {

        const termina__shared__mutex_t * const mutex = termina__shared__mutex__get_mutex(mutex_id);
        const uint32_t ceiling = (MutexProtocol__MrsP == mutex->protocol._variant)
                                 ? mutex->protocol.MrsP._0[core]
                                 : mutex->protocol.Ceiling._0;
        rtems_id scheduler;
        rtems_task_priority held = 0U;

        (void)rtems_scheduler_ident_by_processor(core, &scheduler);
        (void)rtems_task_get_priority(RTEMS_SELF, scheduler, &held);

        test_result(ceiling == held, 40U + core, ceiling, held);

    }

}

#if !defined(TEST_TRACE)

void __real_termina__os__mutex__lock(const termina__id_t mutex_id,
                                     termina__error_code_t * const status);
void __wrap_termina__os__mutex__lock(const termina__id_t mutex_id,
                                     termina__error_code_t * const status);

void __wrap_termina__os__mutex__lock(const termina__id_t mutex_id,
                                     termina__error_code_t * const status) {

    __real_termina__os__mutex__lock(mutex_id, status);
    test_ceilings_check(mutex_id, status);

}

#endif

#endif
