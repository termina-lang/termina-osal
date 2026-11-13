# SMP tests

One folder per feature of the SMP support, added once the feature works.
Each test is a Termina application whose generated code is completed, with
patches, by what the transpiler does not emit yet.

```
smp_tests/
  run_all.sh                  runs every test
  common/                     shared by every test
    test.fin                  Termina declarations of the test helpers
    test_support.c            their C implementation
    run_test.sh               patches, builds, runs and checks a test
  <test>/
    termina/
      src/                    the Termina modules, shared by the platforms
      <platform>/             one Termina project per platform:
        termina.yaml            platform and its interrupt flags
        app/app.fin             the application (differs only in the
                                interrupt names of the platform)
        src -> ../src
        build/                  what today's transpiler generates (never edited)
    smp_patch/
      patches/                one patch per changed file, the same for every
                              platform: patches/main.c.patch changes
                              build/<platform>/main.c
      changes.txt             what the patches change and why
      patch.sh                copies termina/<platform>/build to
                              build/<platform> and applies patches/
      build/<platform>/       the result (not in git: patch.sh recreates it)
    tbuild.sh                 regenerates termina/<platform>/build
    run.sh                    patches, builds and runs every platform
    expected.txt              lines the output must contain
```

## Tests

| Test | Feature | What it checks |
| --- | --- | --- |
| `smp_irq_lock` | locks (step 3) | a counter shared by two tasks and an interrupt handler, under an irq lock with an id; the total must be exact |
| `smp_boot` | SMP platform and scheduler (step 4) | built for 2 cores: with 2 processors the task runs on core 0, RTEMS runs 2 processors, each with its own scheduler; with 1 processor RTEMS stops at boot (missing core) |
| `smp_tasks` | tasks on cores (step 5) | a task on core 0 sends a sequence through a channel to a task on core 1; a third task shares core 1; each task checks its core |
| `smp_irq_lock_2cores` | tasks on cores (step 5) | `smp_irq_lock` with one adder on core 1: the irq lock must exclude the other core, or the total is wrong |
| `smp_except` | quiesce (step 6) | an exception on core 0 while core 1 logs on its own: core 1 must stop before the `system_except` handler runs (no `FAIL 999`) |
| `smp_except_lock` | quiesce (step 6) | the exception is raised inside an irq-locked procedure while core 1 spins on that lock: the quiesce must stop waiting after its time limit, so the handler still runs (`DONE 9`) |
| `smp_fatal` | exception end | one build per way of ending (Termina exception, trap, kernel error, stack overflow, fault in the handler, no handler, two cores failing at once, failed initialization, debug stop, exit): the handler runs at most once, the fatal extension gets the expected source and code, and Termina ends the system (the core that failed in `termina__exec__reboot`, the others parked); an exit ends through RTEMS. The debug stop is skipped on Zynq, where it loops with no debugger |
| `smp_mutex` | mutexes (step 9) | a Ceiling mutex used only on core 1 and an MrsP mutex used from both cores; each counter must reach its exact total |
| `smp_mutex_ceiling` | mutexes (step 9) | one Ceiling mutex per core: the holder must run at the ceiling and get its priority back; prints the time of a lock/unlock pair (`BENCH`) |
| `smp_start` | start of the tasks | two tasks per core, the lower priority created first: the first task to begin on each core is its highest priority one (`BENCH 70`: the gap between the first tasks of the cores) |
| `smp_tasks_4cores` | tasks on cores, 4 cores | the Nexys A7 only: a task on each core passes a sequence through channels from core 0 to core 3, which checks the order; each task checks its core; on cores 1 and 3 a lower priority task created first must still begin after the ring task |
| `smp_mutex_4cores` | mutexes, 4 cores | the Nexys A7 only: an MrsP mutex with one user on each core (ceilings for 4 schedulers) and a Ceiling mutex created for core 3, which leaves Init on core 3 when it creates the MrsP one; each counter must reach its exact total, and on each core the first holder must run at that core's ceiling (`PASS 40`-`43`) |
| `smp_except_4cores` | quiesce, 4 cores | the Nexys A7 only: an exception on core 2 while cores 0, 1 and 3 log on their own: none of them may log after the exception (no `FAIL 999`), and at the end GRMON finds core 2 in `termina__exec__reboot` and the other three in `termina__rtems__exec__park` |

## Running

```sh
./smp_irq_lock/run.sh                           # one test, every platform
./smp_irq_lock/run.sh rtems6-zynq7000-pynqz2    # one test, one platform
./run_all.sh                                    # all of them
```

Each `run.sh` lists its platforms, the number of simulated processors and the
run time in its first lines. The output is in
`<test>/run-<platform>-<n>cpu.log`; a test passes when there is no `FAIL`
line and every line of `expected.txt` is there (a run may name another file,
as `smp_boot` does for its run with a core missing).

The number of cores an application is built for comes from its patched
`config.h` (`TERMINA__APP_CONFIG__CORES`) and `Makefile` (`TERMINA_CORES`),
not from `run.sh`: the simulated processors may differ on purpose.

| Platform | Runs on | Needs |
| --- | --- | --- |
| `rtems5-leon3sf-nexysa7` | TSIM, simulated time | `tsim-leon3` in the `PATH` (or `TSIM=`) |
| `rtems6-zynq7000-pynqz2` | QEMU `xilinx-zynq-a9`, real time | QEMU 9.1 or later at `/opt/qemu` (or `QEMU=`); the `xilinx_zynq_a9_qemu` BSP in `/opt/rtems/6` |
| `rtems5-leon3sf-nexysa7` with `BOARD=1` | the Nexys A7 through GRMON, real time | the board on USB (`grmon -digilent`), and no other GRMON running |

`BOARD=1` runs the LEON3 build on the board instead of TSIM, for any test
(`BOARD=1 ./run_all.sh` too; the Zynq builds still run on QEMU). It resets the
memory delays and calibrates them (`ddr2delay reset`, `ddr2delay scan`) before
each load, and stops GRMON when the run time is over. The `_4cores` tests need
it: TSIM runs at most 2 processors and QEMU's Zynq 2, so without `BOARD=1`
they print `SKIPPED`. The board's UART is slow: a test whose tasks print a lot
between timer ticks can overrun its timers there and not on TSIM.

On QEMU the test is built with the `xilinx_zynq_a9_qemu` board support
package instead of the PYNQ-Z2 one (`RTEMS6_BSP_BASE=`, see
`platform/rtems6-zynq7000-pynqz2/platform.mk`): same processor and flags, but
the clocks and memory of the emulated board. QEMU older than 9.1 emulates a
single core.

## Tracing the OSAL paths

```sh
./smp_mutex/run.sh -debug                    # one test, every platform
./run_all.sh -debug                          # all of them
TRACE_BUDGET=50 ./smp_irq_lock_2cores/run.sh -debug rtems5-leon3sf-nexysa7
```

`-debug` builds the test with `-DTEST_TRACE` and links it with
`-Wl,--wrap=<function>` for the OSAL functions listed in `TRACE_WRAPS`
(`common/run_test.sh`). Their calls go first through a wrapper in
`common/test_support.c`, which prints a line and calls the real function: the
OSAL does not change. The `TRACE` lines are also copied to
`<test>/trace-<platform>-<n>cpu.log`; the test is checked as usual.

```
TRACE t=<us since the first trace> c<core> <event> <details>
```

| Event | When |
| --- | --- |
| `task_init`, `mutex_init`, `irq_lock_init` | each object created, with its core, priority or ceilings |
| `move_self` | Init moving to a core and back (a Ceiling mutex for core N) |
| `res_lock`, `res_unlock` | a resource procedure taking and releasing its lock: owner and lock |
| `irq_lock`, `mutex_lock` | one line per lock/unlock pair, printed after the release: how long the acquisition took |
| `irq_lock_wait`, `mutex_lock_wait` | the same, when it took longer than `TRACE_WAIT_NS` (10000): another core or a lower priority held it |
| `raise_irq` | a test interrupt raised by `test_raise_irq` |
| `quiesce` | `enter` on each core that raises; `this core runs alone` on the one that owns it |
| `park` | a core stopped by the quiesce of another one |
| `fatal`, `kernel_failure` | the fatal extension of RTEMS, and the kernel failure it raises (with `smp_boot`'s wrap) |

Initialization and fatal-path events always print. The frequent ones print
their first `TRACE_BUDGET` occurrences on each core (10 by default) and are
counted after that: each `DONE` line is followed by `TRACE summary` lines
with the counts and the longest wait. Nothing is printed while an irq lock
or a mutex is held, so that the trace does not lengthen the sections it
measures; the timing of the tests still changes, so use it to follow the
paths, not to measure them. Times come from `rtems_counter_read`: 1 us
resolution on LEON3.

The owner of an event that a periodic timer delivers is not reliable:
today's generated code leaves `timer_connection.task.task_id` uninitialized,
so `res_lock task=<n>` may show any number for those calls.

## Running a test by hand

```sh
./console.sh smp_mutex                         # LEON3, console of TSIM
./console.sh -O0 smp_mutex rtems6-zynq7000-pynqz2
./console.sh -gdb -debug smp_except rtems5-leon3sf-nexysa7 2
```

`console.sh [-debug] [-gdb] [-O0] <test> [<platform>] [<cpus>]` applies the
patches and builds the test as its `run.sh` does, then starts the simulator in
the terminal with the program loaded and stopped; nothing is checked. The
platform defaults to the first one of the test's `run.sh`, the processors to
its `CPUS` (2 when it has none). `-O0` builds with `-O0 -g3`
(`TERMINA_PROFILE=debug`), `-debug` adds the trace.

- **LEON3, TSIM console** (default): at the `tsim>` prompt, `bp termina__app__init`
  sets a breakpoint (`break` is a Tcl keyword there), `run` starts, `cont` and
  `step` go on, `bt`, `reg` and `hist` show the state, `cpu 1` selects core 1,
  `help` lists everything.
- **LEON3, `-gdb`**: TSIM waits for GDB on port 1234 (`GDB_PORT`). In another
  terminal: `sparc-gaisler-rtems5-gdb <bin>`, `target extended-remote :1234`,
  `load`, `break ...`, `continue`. RCC's GDB needs `libncursesw.so.5`;
  `gdb-multiarch` works as well (`SPARC_GDB` changes the suggestion).
- **Zynq, QEMU**: always stopped at reset waiting for GDB on port 1234; the
  console of the application is the terminal (Ctrl-a x quits). In another
  terminal: `/opt/rtems/6/bin/arm-rtems6-gdb <bin>`, `target remote :1234`,
  `break ...`, `continue`. `info threads` shows one thread per core.

The script prints these commands, with the path of the binary, when it starts.

## Following how the system ends

```sh
./trace.sh leon3 trap        # one case on TSIM
./trace.sh zynq 3            # by number, on QEMU and GDB
./trace.sh board all         # every case on the Nexys A7, through GRMON
```

`trace.sh <leon3|zynq|board> <case|all>` builds a case of `smp_fatal`, sets a
breakpoint on each function of the exception path and writes down every hit
with its core (`c0 <function>`), the console lines of the test, where core 1
ended and the fatal cause. The cases are the `CASES` of `smp_fatal/run.sh`. Each
trace goes to `smp_fatal/trace-flow-<target>-<name>.log`.

For `board`, only one GRMON can use the JTAG link. `ddr2delay scan` runs first,
because the memory does not work without it after the board is programmed.

## Changing the patches

You never write a patch by hand. The patches are the same for every platform,
so make the changes on one of them:

1. `./smp_patch/patch.sh` to get `smp_patch/build/<platform>` with the current
   patches.
2. Edit the files in `smp_patch/build/<platform>`.
3. `./smp_patch/patch.sh save <platform>` writes `smp_patch/patches` from your
   edits and applies them to the builds of the other platforms.
4. Update `smp_patch/changes.txt`.

`patch.sh` (and so `run.sh`) refuses to recreate `smp_patch/build/<platform>`
while it has edits that are not saved.

After changing the Termina sources, run `./tbuild.sh`, then `./run.sh`. If a
patch no longer applies, `patch` says which file: redo that change in
`smp_patch/build/<platform>` and save again.

## Adding a test

1. Copy a test folder and rename it; change `name:` in every
   `termina/<platform>/termina.yaml`.
2. Write the Termina modules in `termina/src` (`src/lib/test.fin` is a link to
   `common/test.fin`) and the application in each `termina/<platform>/app`,
   and run `./tbuild.sh`. Raise interrupts with `test_raise_irq(n)`: test
   interrupt `n` is `irq_<10+n>` on LEON3 and `fpga_<n>_irq` on Zynq.
3. Empty `smp_patch/patches`, run `./smp_patch/patch.sh`, make the changes in
   `smp_patch/build/<platform>`, run `./smp_patch/patch.sh save <platform>`,
   write `changes.txt`.
4. Write `expected.txt` and adjust the first lines of `run.sh`.

## Output of the helpers

| Line | Printed by |
| --- | --- |
| `PASS <tag>` / `FAIL <tag> ...` | `test_check`, `test_expect_core` |
| `LOG <tag> <value>` | `test_log` |
| `LOG 910 <source>`, `LOG 911 <code>` | a kernel failure, in tests linked with `--wrap=termina__except__kernel_failure` |
| `DONE <id>` | `test_done` |

The full list of helpers is in `common/test.fin`.
