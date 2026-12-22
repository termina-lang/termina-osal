# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html)
with pre-1.0 semantics: while in `0.x`, minor bumps may include breaking changes.

The OSAL version is kept in lockstep at the `MAJOR.MINOR` level with the
[Termina transpiler](https://github.com/termina-lang/termina): the same
`v0.X.Y` major and minor on both repositories guarantees compatibility.
Patch versions on either side are interchangeable.

## [Unreleased]

### Fixed

- The handler of `system_except` of a test build wrote the record of an
  `EArraySliceInvalidRange` 8 bytes past its buffer on a platform of 64 bits,
  `posix-gcc`. In the release profile the C library ended the process, and
  the test reported the case as ended without the record of an exception.
  The buffer now holds the largest variant of `Exception` on any platform.

## [0.8.1] - 2026-11-27

### Changed

- The platforms that build with GCC's static analyser (RTEMS on the LEON3,
  the Zynq-7000, the NOEL-V and Spike) use `-fanalyzer` only outside the
  release profile. At `-O2` the analyser reports as uninitialized the fields
  of an enumeration value that a copy carries and the code never reads, and
  those warnings reached the build of a delivered program. The flag does not
  change the generated code.

## [0.8.0] - 2026-11-27

### Added

- `termina__deque__take_back` in `termina/deque.h`, which takes the box at the
  back of a deque, or gives None if the deque is empty.

- `termina/coverage.h`, included from `termina.h`, with
  `TERMINA__COVERAGE__PLACEMENT`, which places the coverage flags of the
  transpiler in the section `TERMINA__COVERAGE__SECTION` when a platform
  defines it, and in the `.bss` otherwise, and the witness
  `termina__cov__w`, which records the value of a decision or a condition
  and returns it.
- The platform `freertos10-stm32l432-nucleol432kc` defines
  `TERMINA__COVERAGE__SECTION` as `.termina_cov`, which its linker script
  places as `NOLOAD` at the start of `RAM2`.

### Changed

- On `freertos10-stm32l432-nucleol432kc`, the NMI, MemManage, BusFault,
  UsageFault and DebugMon raise `EProcessorFault` as the HardFault does,
  with the exception number of the IPSR as its kind (2 to 6, and 12),
  instead of looping in the `Default_Handler` of the startup code, which is
  gone. The startup code has no weak symbols: `Reset_Handler` is global and
  SVC and PendSV go to the handlers of FreeRTOS. The only weak symbol left
  is `vPortSetupTimerInterrupt` of the FreeRTOS port, which `vendor/` keeps
  as the kernel ships it.

- The linker script of the platform `freertos10-stm32l432-nucleol432kc`
  is `nucleo-l432kc.ld`, formerly `STM32L432XX_FLASH.ld`. A project that
  copies it as its own `linker-script` takes it from the new name.
- The CMSIS headers of ARM and the device headers of ST of
  `freertos10-stm32l432-nucleol432kc` move from its include folder to
  `vendor/CMSIS-Core-5` (`CMSIS_5` 5.6.0) and `vendor/cmsis-device-l4-1`
  (`cmsis_device_l4` v1.7.4), each with a lock file. `stm32l4xx.h` is now the
  original of ST instead of the copy trimmed by STM32CubeMX. The binary does
  not change.
- `vendor/FreeRTOS-Kernel` is renamed `vendor/FreeRTOS-Kernel-10`.
- CMSIS Core goes from 5.6.0 to 5.9.0 and the STM32L4 device headers from
  v1.7.4 to v1.7.5. The 18 `-Wsign-conversion` warnings of `core_cm4.h` are
  gone, and the binary of the NUCLEO OBDH does not change.
- The platform of the NOEL-V on the Arty A7 is `rtems6-noel32imafd-artya7`,
  formerly `rtems6-noel32im-artya7`, on the `noel32imafd` board support
  package of RTEMS 6 with `-march=rv32imafd -mabi=ilp32d`. The atomic
  operations are instructions of the A extension instead of calls to
  libatomic, and the context of every task keeps the registers of the
  floating-point unit.

### Fixed

- On `posix-gcc`, a test whose initialization failed restarted in a loop,
  since the `main` of the platform always called `execvp`. A test now
  halts, and `termina__exec__reboot` takes the same path in a test and in
  the application.
- On the RTEMS platforms, a task with a `stack_size` above the minimum of the
  kernel can be created. `CONFIGURE_EXTRA_TASK_STACKS` reserves
  `TERMINA__APP_CONFIG__TASK_STACK_MEMORY` minus the minimum of each task,
  which RTEMS already reserves. `config.h` has to define
  `TERMINA__APP_CONFIG__TASK_STACK_MEMORY`, which the transpiler 0.8 does.

## [0.7.0] - 2026-11-06

### Added

- The platform `rtems6-zynq7000-pynqz2` maps `0x40000000` to `0xC0000000`,
  the windows `M_AXI_GP0` and `M_AXI_GP1` of the programmable logic, as device
  memory, with its own `zynq_setup_mmu_and_cache` in place of the weak one of
  the BSP. An access to an IP of the PL raised a data abort.
- Deques in `termina/deque.h`: `termina__deque_t`, a queue of boxes over an
  array that the application declares, with `termina__deque__init`,
  `termina__deque__take`, `termina__deque__put`, `termina__deque__put_front`,
  `termina__deque__try_put` and `termina__deque__replace`. A put into a full
  deque raises `ERuntimeFailure` with the new operation
  `termina__runtime_operation__deque_put` and the error code
  `termina__error__deque_full`.
- `termina__task__set_current_priority` and `termina__task__reset_priority`
  in `termina/task.h`, which set the priority of the calling task to one of
  an application task, 1 to 253, and bring it back to the one it was created
  with. A priority out of that range fails with the new error code
  `termina__error__invalid_priority`.
- `termina__msg_queue__try_recv`, which receives from a queue without
  blocking and sets `received` to false on an empty queue, and
  `termina__msg_queue__get_pending`, which gives the number of messages in a
  queue, in `termina/msg_queue.h`.
- The record of the test runtime, built only when the Makefile sets
  `TERMINA_TEST=1`, which also defines `TERMINA__TEST`: `termina/test/test.h`
  with the header of the record, `termina__test__init`, which the `main` of
  each platform calls before `termina__app__init`, and `termina__test__end`,
  which writes the `END` record and stops the machine. Posix maps the record
  from the file of the environment variable `TERMINA_TEST_RECORD`, and the
  targets take it from the objects of the generated C. In a test build
  `termina__exec__reboot` stops the machine instead of restarting it.
- The checks of a test in `termina/test/checks.h`: the object `test_checks`
  and the functions `TestChecksEntry__check`, `TestChecksEntry__check_eq_*`
  for each basic type, `TestChecksEntry__fail` and `TestChecksEntry__step`.
  A check that fails writes a record with the last step, its return address
  and, in a `check_eq`, the two values, and the case goes on. The harness of
  a unit test calls `termina__test__selected`, `termina__test__case_begin`
  and `termina__test__case_end`, in `termina/test/test.h`.
- The test clock in `termina/test/clock.h`: the object `test_clock`,
  `TestClockEntry__advance`, and `termina__test__clock__reset`, in
  `termina/test/test.h`. With `-DTERMINA__TEST__CLOCK`,
  `SystemEntry__clock_get_uptime` reads the test clock.
  `TestChecksEntry__check_elapsed` fails when more than `max` has elapsed
  since `t0`; on posix without the test clock it writes the time elapsed
  without a verdict. Both take their `TimeVal` by value, as the generated
  access ports pass it.
- The end of a concurrent test in `termina/test/scenario.h`: the object
  `test_scenario`, `termina__test__scenario__init`, which creates the queue
  of the harness and opens the scenario as case 1 of the record,
  `TestScenarioEntry__finish`, whose first call writes `FINISH`, sets the
  finished flag and wakes the harness, and `termina__test__scenario__harness`,
  which waits for it, disables the interrupts and ends the test.
- The test components of a unit test. `termina/test/pool.h`: the `TestPool`,
  `termina__test__pool_t`, a pool with the counters `max_in_use` and
  `pending_fails`, and its functions `termina__test__pool__init`, `__alloc`,
  `__free`, `__in_use`, `__max_in_use` and `__fail_allocs`.
  `termina/test/channel.h`: the access port of a `TestChannel`,
  `termina__test__channel_access_t`, with `termina__test__channel__pending`,
  `__take` and `__flush`. `termina/test/emitter.h`: the `TestEmitter`,
  `termina__test__emitter_t`, its access port and
  `termina__test__emitter__fire`, which delivers the event to a task or runs
  the action of a handler at priority 1.
- `termina__test__except_hook`, in `termina/test/test.h`, the handler of
  `system_except` of a test build, which writes the `EXCEPTION` record with
  the running task, the variant of the exception and its fields.
- The runtime operations `termina__runtime_operation__task_priority`, for a
  failure to change the priority of a task,
  `termina__runtime_operation__test_reset`, for a failure of the reset before
  a case of a test, and `termina__runtime_operation__test_finish`, for a
  failure of the queue of the harness of a concurrent test.
- `termina__app__disable_protection`, in `termina/app.h`, which the
  transpiler generates when the handler of `system_except` reaches a resource
  or a pool protected by a lock. `config.h` must define
  `TERMINA__APP_CONFIG__EXCEPT_PROTECTED`, and when it is above 0 the runtime
  calls the function after the quiesce and before the handler, so that the
  handler takes none of those locks. This release needs a matching
  transpiler.
- `TERMINA_LINKER_SCRIPT`, the linker script of the project, which the
  transpiler sets in the Makefile when the manifest names one. On the Nexys
  A7 and the PYNQ-Z2 the build links with it instead of the `linkcmds` of the
  BSP (`-qnolinkcmds`), and the script may `INCLUDE linkcmds.base`. On the
  NUCLEO-L432KC it replaces `STM32L432XX_FLASH.ld`, its default.
- The `rtems6-rv32im-spike` platform, RTEMS 6 on the RV32IM of the Spike
  simulator, and the `rtems6-noel32im-artya7` platform, RTEMS 6 on a NOEL-V
  RV32IM on the Arty A7 board, with their `platform.mk`, their `exec.c` and
  their `except.c`, and their lists of reserved names in `tools/reserved`.
- `termina__shared__msg_queue__flush` removes every message of a queue in
  one call, through `termina__os__msg_queue__flush` of each back-end:
  `rtems_message_queue_flush` on RTEMS, `xQueueReset` on FreeRTOS, and the
  release of the items of the queue on posix.
- `tools/reserved/gen-reserved.sh` also lists, as `linkedNames`, the global
  symbols that a platform links and that no header declares, such as the
  start label of the LEON3 BSP. The transpiler rejects them as names of the
  program (SE-213).

### Changed

- `ERuntimeFailure` and `EMsgQueueSendError` carry the address of the call
  to the runtime as their first field, and `termina__except__runtime_failure`
  and `termina__except__msg_queue_send_error` take it as their first
  parameter. The functions that the module calls (`termina__pool__alloc`
  and `__free`, `termina__deque__put` and `__put_front`,
  `termina__resource__lock` and `__unlock`, `termina__out_port__send`, and
  the `alloc` of a `TestPool` and `fire` of a `TestEmitter`) pass their
  return address; the operations that the runtime runs alone pass 0.
  `termina__shared__msg_queue__deliver` takes the address as its last
  parameter. This release needs a matching transpiler.
- The functions `SystemEntry__*` take the system entry object after the
  event, `void * const termina__this` (`const` in `clock_get_uptime`), and
  take its lock from it instead of from the global `system_entry`, as the
  procedures of a resource do. This release needs a matching transpiler.
- Every platform compiles with `-ffunction-sections -fdata-sections` and links
  with `--gc-sections` (`-dead_strip` on macOS), so the functions and data
  that nothing uses are left out of the binary, and the linker writes the link
  map next to it, as `<binary>.map`, with the sections it discarded. The
  `platform.mk` of the Nucleo and of the PYNQ no longer set these flags
  themselves.
- `termina.h`, `termina/pool.h`, `termina/system/sys_print.h` and
  `termina/system/sys_read.h` no longer include `config.h`, so the object code
  of the modules of an application does not depend on its deployment. The
  headers and sources of the OSAL that read `config.h` include it themselves.
  The buffer sizes of `sys_print` and `sys_read` come as `-D` flags from the
  generated Makefile, 256 by default. This release needs a matching
  transpiler.
- Every platform builds the `release` profile with `-O2 -g` and the `debug`
  one with `-O0 -g3`, as the Nexys and the PYNQ already did, and the flags of
  the profile are set in `platform/common.mk` instead of in each
  `platform.mk`. The POSIX platform and the Nucleo built both profiles with
  `-O0 -g3`, the Nucleo with `-gdwarf-2` as well.
- The folder of the toolchain of each board platform is taken from a variable
  of its own, which the environment or the command line of make may set:
  `TERMINA_RCC_DIR` (`/opt/rcc` by default) for the Nexys, from which the
  compiler and the RTEMS headers come, `TERMINA_RTEMS6_DIR` (`/opt/rtems/6`)
  for the PYNQ, which replaces `RTEMS6_PREFIX`, and
  `TERMINA_ARM_NONE_EABI_DIR` (`/opt/arm-none-eabi`) for the Nucleo. The
  compiler of the Nexys was fixed to `/opt/rcc`, and the one of the Nucleo
  was looked up in `PATH`, which no longer happens: a machine that has the
  toolchain elsewhere sets the variable or links `/opt/arm-none-eabi` to it.
- `CROSS` is defined with `=` instead of `:=` in every `platform.mk`, so its
  definition can be read unexpanded and still names the variable of the
  toolchain.
- The POSIX platform links with `-Wl,--build-id=none` outside Darwin. The GCC
  of Ubuntu adds a build ID by default, a hash of the whole binary that
  changes with its debugging information, so two builds of the same code
  differed even after removing that information.
- Every platform compiles with `-fno-optimize-sibling-calls` in both profiles,
  set in `platform/common.mk`. With `-O2`, a call in tail position became a
  jump, such as the one to `termina__resource__unlock`, and the return
  address that the runtime records for a failed check or an exception
  pointed into the caller of the function that made the call.
- Each interrupt lock has an identifier. `termina__resource_lock_type_t`
  gains the member `irq`, with its `lock_id`, and `config.h` must define
  `TERMINA__APP_CONFIG__IRQ_LOCKS`, 0 when the application has none.
  `termina__os__irq_lock` and `termina__os__irq_unlock` take the identifier,
  and each back-end keeps what it needs to release the lock in a table
  indexed by it: the interrupt level on RTEMS, and on FreeRTOS the mask taken
  in a handler. `termina__resource__lock` returns nothing and
  `termina__resource__unlock` no longer takes its value. This release needs
  a matching transpiler.
- The fatal extension of RTEMS raises `EKernelFailure` for
  `RTEMS_FATAL_SOURCE_EXIT`, as for any other source. It ignored that source
  while `termina__exec__reboot` went through `rtems_shutdown_executive`,
  which the RTEMS boards no longer call.

### Removed

- Actions return nothing, so the action types of `termina/emitter.h` return
  `void` and the back-ends call the action of a timer, an interrupt or
  `system_init` without checking a status. `EActionFailure` leaves
  `Exception`, together with `ExceptSource`, `termina__except__action_failure`
  and `termina__shared__except__handler_failure`. `Status__i32` leaves the
  prelude: the transpiler generates it in the application that uses it. This
  release needs a matching transpiler.
- `SystemEntry__delay_in` leaves `termina/system/sys_time.h`, since the
  language no longer has `delay_in`. The delay of each back-end stays inside
  the OSAL as `termina__os__time__delay_in`. This release needs a matching
  transpiler.
- `termina__lock_t` leaves `termina/lock.h`, since the state of an interrupt
  lock stays inside the OSAL. This release needs a matching transpiler.

### Fixed

- `termina__pool__alloc` on an exhausted pool left the variant of the option
  as it was and wrote NULL in the data of `Some`. It now sets the option to
  `None`. The generated code sets the option to `None` before the call, so
  only C that calls the function directly was affected.
- `termina__pool__alloc` with an invalid pool identifier returned `None`, as
  if the pool were exhausted. It now raises `ERuntimeFailure` with the new
  operation `termina__runtime_operation__pool_alloc` and
  `termina__error__invalid_id`, after releasing the lock of the pool.
- `tools/extern/link.sh` failed without a message when the deployment
  declared no extern function, such as a test that does not import the
  module that declares them, since `objcopy --keep-global-symbols` fails on
  an empty list; every symbol of the extern C now becomes local. A failure of
  the script no longer leaves the relocatable object behind, which make took
  as up to date in the next build.
- The POSIX platform asked `pthread_attr_setstacksize` for the stack size of
  each task and of the idle task, 4096 bytes by default, below the
  `PTHREAD_STACK_MIN` of glibc (16384); the call failed unchecked and the
  thread got the default stack of the system. The threads now get that
  default on purpose, since the stack size of a task is the one of the
  target, and a failure of `pthread_create` sets `termina__error__os_failure`.
- The scheduler of the POSIX platform appended the running task to its ready
  list, behind a task of the same priority that it had made ready, which then
  preempted it. The running task now keeps its place at the head, as on RTEMS
  and FreeRTOS.
- The FreeRTOS back-end passed the argument of a task to `xTaskCreate`, and
  the entry of the task read it as the identifier of the task. It worked
  because the first field of a task class is its identifier; the entry now
  receives the identifier.

## [0.6.0] - 2026-10-15

### Added

- `platform/common.mk`, included by the Makefile the transpiler generates: C11
  strict flags on every platform, a `cppcheck` target, and a `cppcheck-misra`
  target that runs the MISRA addon with the mandatory and required rules. The
  exit code of cppcheck is set with `CPPCHECK_ERROR_EXITCODE` (0 by default).
- `termina__system_init__dispatch`, which dispatches the initial event from the
  runtime.
- Run-time bound check of the shift amount.
- Run-time checks of signed arithmetic and of divisors in `termina/check.h`:
  `termina__check__{add,sub,mul,div,mod}_{i8,i16,i32,i64}`, which carry out
  the operation once they have checked that its result is representable, and
  `termina__check__divisor_{u8,u16,u32,u64,usize}` for unsigned divisions and
  remainders. They raise the new exceptions `EArithmeticOverflow` and
  `EDivisionByZero`, and do not depend on the width of `int`.
- In the `debug` profile, the runtime stops at a breakpoint before a reset; on
  `rtems5-leon3sf-nexysa7` the optimization level follows the profile.
- `tools/reserved`, which generates the lists of names that each platform
  reserves, read by the transpiler.
- `termina/app.h` declares the global initialization function, and the common
  types include `<stdbool.h>`.
- The GCC static analyzer runs on `rtems5-leon3sf-nexysa7`.
- `ERuntimeFailure`, raised with the operation and the error code when the
  runtime fails to take or give back a mutex, to arm a periodic timer or to make
  a task ready to run. These failures were ignored before.
- The `rtems6-zynq7000-pynqz2` platform: RTEMS 6 on the Zynq-7000 of the
  PYNQ-Z2 board, built with the `arm-rtems6` tools and the `xilinx_zynq_pynq`
  board support package, installed under `RTEMS6_PREFIX` (`/opt/rtems/6` by
  default).
- `vendor/FreeRTOS-Kernel`, the files of the FreeRTOS kernel that the platforms
  build, as the tag of `FreeRTOS/FreeRTOS-Kernel` holds them, and
  `vendor/FreeRTOS-Kernel.lock`, which records the tag, the commit and the hash
  of each file. `tools/vendor/vendor.sh` fetches the copy and verifies it.
- The `EProcessorFault` and `EKernelFailure` variants of `Exception`, raised
  through `termina__except__processor_fault` and
  `termina__except__kernel_failure`. Faults of the processor and fatal errors
  of the operating system now reach the `system_except` handler before the
  reboot:
  - `rtems`: a fatal extension of RTEMS. A processor exception goes through
    `termina__rtems__platform__processor_fault`, which each RTEMS platform
    implements from the exception frame; any other source but a shutdown
    raises `EKernelFailure`.
  - `freertos10-stm32l432-nucleol432kc`: the HardFault entry of the vector
    table, with `CFSR` and `MMFAR` or `BFAR`. `configASSERT` raises
    `EKernelFailure`.
  - `posix`: `SIGSEGV`, `SIGBUS`, `SIGFPE` and `SIGILL`.
- The `EStackOverflow` variant of `Exception`, raised through
  `termina__except__stack_overflow` with the identifier of the task whose stack
  overflowed, or `TERMINA__ID__INVALID` when the stack is not of a task of the
  application. On RTEMS 6 the stack checker is enabled and the OSAL is its
  reporter; on FreeRTOS `vApplicationStackOverflowHook` raises it
  (`configCHECK_FOR_STACK_OVERFLOW` 1). Both find the task in the task table
  of the back-end.
- `termina__exec__handover`, which the code generated for a call to an
  `extern noreturn` function calls first. It leaves nothing else able to run
  or interrupt, as the fatal path does.
- `termina_extern_link` in `common.mk`, which links the objects of the extern C
  sources of a project and the static libraries of the platform into one
  relocatable object with `tools/extern/link.sh`. Only the extern functions
  stay global, and the script checks that no global is defined twice, that
  every extern function is defined, that nothing is undefined outside the C
  library and `libgcc`, and that there are no constructors or mutable state.
  Each platform sets `LD`, `OBJCOPY`, `NM` and `OBJDUMP`. The extern C is
  compiled with `-fno-common`.
- Error codes `termina__error__invalid_block` (210) and
  `termina__error__no_handler` (211), and runtime operations `pool_free` (4),
  `task_dispatch` (5) and `irq_dispatch` (6).

### Changed

- **BREAKING**: the API, its macros and the internals of the back-ends move to
  the `termina` namespace (`termina__<module>__<name>`, `TERMINA__*`), together
  with the builtin types, struct fields and parameters shared with the generated
  code. Requires `termina v0.6.x`.
- **BREAKING**: the mutex takes its locking protocol as a `MutexProtocol` tagged
  value.
- **BREAKING**: `shared/shared.mk` moves to `platform/common.mk`.
- **BREAKING**: the functions of the runtime return a `termina__error_code_t`.
  The initialization of the application returns the function whose
  initialization failed, and an operation that fails while the application runs
  returns its cause, the same on every operating system, which the exception it
  raises carries.
- **BREAKING**: `termina__pool__area_length` gives the length of the memory
  area of a pool in elements of `max_align_t` and replaces
  `termina__pool__size`.
- **BREAKING**: `termina__task_prio_t` is a `uint32_t`. Application tasks take
  priorities from `TERMINA__TASK__MAXIMUM_PRIORITY` (1) to
  `TERMINA__TASK__MINIMUM_PRIORITY` (254), and `TERMINA__TASK__IDLE_PRIORITY`
  (255) is the one of the idle task. The FreeRTOS timer daemon runs at 0, which
  RTEMS does not accept for an application task.
- The `cppcheck` targets also take the header directories of the project from
  `PROJECT_INCLUDE_DIRS`, which the Makefile generated by `termina v0.6.x`
  compiles with `-iquote`.
- The size of the interrupt table comes from the generated `config.h`.
- The system primitives are split into `sys_print`, `sys_read` and `sys_time`,
  and every exception is raised through one path in the shared layer.
- The lock type is unsigned.
- **BREAKING**: `os/rtems5` becomes `os/rtems`, shared by the RTEMS 5 and
  RTEMS 6 platforms, with its header `termina/os/rtems/name.h`. The `Init` task
  moves from the platform to `os/rtems/src/main.c`, and the reboot from
  `os/rtems` to the platform.
- **BREAKING**: the RTEMS back-end provides no console: `rtems5-leon3sf-nexysa7`
  builds the time procedures of the system entry only, as the FreeRTOS back-end
  does.
- **BREAKING**: `freertos10-stm32l432xx` is renamed `freertos10-stm32l432-nucleol432kc`.
- **BREAKING**: `rtems5-leon3-nexysa7` is renamed `rtems5-leon3sf-nexysa7`. The
  platform compiles for soft-float, and in Gaisler's naming `leon3` is the
  board support package with a floating-point unit.
- `termina__os__except__enter` becomes `termina__os__exec__quiesce`, in the
  `exec.c` of each back-end.
- **BREAKING**: the action of the `system_except` handler receives the event as
  its first parameter, as the actions of the other emitters do, and the handler
  is registered through a connection, like the one of `system_init`.
- The RTEMS back-end installs an interrupt with
  `rtems_interrupt_handler_install`, which takes the vector number of the board
  support package, instead of `set_vector`, which only the SPARC ones declare. An
  installation that RTEMS rejects fails with `termina__error__os_failure`.
- The FreeRTOS kernel moves from V10.3.1 to V10.6.2 and comes unchanged from its
  repository. `FreeRTOSConfig.h` sets `configUSE_PORT_OPTIMISED_TASK_SELECTION`
  to 0, which the previous copy set inside `portmacro.h`.
- `termina__resource__lock` and `termina__resource__unlock` take the lock type
  as read only, so a procedure that takes `&self` can lock its resource.
- `termina__exec__reboot` no longer calls `rtems_shutdown_executive`, which ran
  the fatal extensions and printed through the console of the board support
  package. `rtems6-zynq7000-pynqz2` resets the processing system through
  `PSS_RST_CTRL` of the SLCR. `rtems5-leon3sf-nexysa7` stops the processor in
  error mode, since the board has no watchdog wired to its reset.

### Fixed

- `termina__pool__free` takes the lock of the pool, as `termina__pool__alloc`
  does. It updated the list of free blocks without it, so an allocation that
  preempted or interrupted it could corrupt the list.
- Every declaration names and qualifies its parameters as its definition does
  (the mutex, `delay_in`, interrupt, pool, task, message queue and character
  print entries differed), and the entries that raise an exception, which never
  return, are declared `_Noreturn`.
- `posix`: the thread that turns the standard input into the keyboard
  interrupt waits again when a signal interrupts it, and when the standard
  input is closed with nothing left to read it prints a warning and stops.
  It used to stop silently on any of them, and to fire the interrupt on every
  tick once a pipe was closed on systems that report it as readable.
- `posix-gcc` line-buffers standard output.
- `posix`: a queued message checks its data buffer, not the item.
- `rtems5-leon3sf-nexysa7` builds with the C11 strict flags and compiles the
  shared `sys_time` source; `freertos10-stm32l432-nucleol432kc` builds the
  shared system sources.
- `tools/reserved` takes the name of a function from its own declarator. A
  function with a parameter that is a pointer to a function was listed under
  the return type of that parameter.
- The blocks of a pool are aligned to `max_align_t`. `termina__pool__init`
  rejects a memory area that is not so aligned or does not hold a single block,
  and `termina__pool__free` takes back only the address of a block.
- A send through an out port raises `EMsgQueueSendError` when the message does
  not reach the queue of the channel or the event does not reach the queue of
  the task. Periodic timers and interrupts connected to a task deliver through
  the same path and raise the same exception.
- The action of a handler connected to a periodic timer or an interrupt that
  returns a failure raises `EActionFailure`, so the `system_except` handler runs
  before the reboot.
- The action connected to a periodic timer receives the time at which the timer
  was due. On `posix`, the next expiry is one period after that time, where it
  used to drift by the tick that served the timer.
- Every platform reboots when the initialization of the application fails,
  instead of starting the scheduler with part of the application initialized.
- `rtems5`: a periodic timer due in less than a tick, or already due, is armed
  for the next tick. It used to be armed for zero ticks, which RTEMS rejects,
  and the failure raised `ERuntimeFailure`. The interval up to the next expiry
  is rounded up, so the timer no longer fires a tick early.
- `freertos10`: the uptime, and the time that a periodic timer passes to its
  action, count the times the 32-bit tick count of the kernel wraps around, so
  they keep increasing after 2^32 ticks (49.7 days at a tick of 1 ms).
- `freertos10`: the initialization of a periodic timer that the kernel cannot
  create fails with `termina__error__os_failure`, where it used to succeed.
- `freertos10`: locking a mutex raises the task to the priority of the ceiling,
  and unlocking it returns an error when the caller is not the owner.
- `freertos10`: a send to a full queue fails, as on the other back-ends, instead
  of waiting for room.
- `posix`: in the `debug` profile the runtime stops at `SIGTRAP`, which it used
  to keep blocked, also when the initialization of the application fails.
- `posix`: `SIGTERM`, `SIGSEGV`, `SIGBUS`, `SIGFPE` and `SIGILL` stay unblocked.
- `termina__pool__free` raises `ERuntimeFailure` with operation `pool_free`
  when the address is not the start of a block of the pool or the pool is not
  valid. It returned without freeing anything.
- `freertos10`: an interrupt with no handler raises `ERuntimeFailure` with
  operation `irq_dispatch`, instead of rebooting without calling the
  `system_except` handler.

## [0.5.0] - 2026-06-19

### Changed

- **BREAKING**: `SystemEntry__print`, `SystemEntry__println` and
  `SystemEntry__read` no longer take a `size` argument. The buffer length is
  fixed by the `__TERMINA_SYS_PRINT_OUTPUT_BUFFER_SIZE` and
  `__TERMINA_SYS_READ_INPUT_BUFFER_SIZE` macros, taken from the project's
  generated `config.h`; `sys_print.h` and `sys_read.h` fall back to 256 if the
  macros are not defined. Requires `termina v0.5.x`.


## [0.4.0] - 2026-06-18

### Added

- Runtime support for the `f32`/`f64` floating-point types: `float32_t` and
  `float64_t` typedefs in `api/termina/float.h` (mapped to `float`/`double`
  with static IEEE-754 binary32/binary64 checks) and the Prelude bit
  reinterpretation functions `f32_to_bits`/`f32_from_bits` and the `f64`
  variants. `float.h` is included from `termina.h`.
- `print_f32`/`println_f32`/`print_f64`/`println_f64` in the `SysPrint`
  interface, implemented for POSIX (`printf "%g"`) and RTEMS5 (`snprintf "%g"`
  plus `printk`, since `printk` has no floating-point conversions).

### Changed

- Bumped minor to `v0.4.0` to track transpiler `v0.4.0` (lockstep). The float
  runtime above is required by code generated by the new transpiler.


## [0.3.1] - 2026-05-25

### Fixed

- `platform/rtems5-leon3-nexysa7/platform.mk` no longer hardcodes the
  versioned RCC install path (`/opt/rcc-1.3.2-gcc/...`) for the BSP
  include directory; it now consistently uses the `/opt/rcc/` symlink,
  matching the `CROSS` prefix already defined at the top of the file.
  This makes the OSAL resilient to RCC version bumps inside the
  development container.

## [0.3.0] - 2026-05-25

### Added

- Initial release under the formal versioning policy, aligned with the
  Termina transpiler `v0.3.0`. Earlier history is preserved in `git log`
  but not catalogued here.
