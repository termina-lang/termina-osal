# SMP tests

One folder per feature of the SMP support, added once the feature works.
Each test is a Termina application written as it will be once Termina knows
cores, with the C code the transpiler should generate for it. Until the
transpiler does, the tests run that expected code.

```
smp_tests/
  test.sh                     menu to run the tests (see Running)
  gen.sh                      generates and compares the code of a test
  run_all.sh                  runs every test
  common/                     shared by every test
    test.fin                  Termina declarations of the test helpers
    test_support.c            their C implementation
    run_test.sh               builds, runs and checks a test
  <test>/
    termina/                  the Termina sources, with the new syntax
      src/                    the Termina modules, shared by the platforms
      <platform>/             one Termina project per platform:
        termina.yaml            platform and interrupt flags
        app/app.fin             the application, with #[core(n)] (differs
                                only in the interrupt names of the platform)
        src -> ../src
    generated-current/<p>/    what the installed transpiler generates from
                              termina/ (only gen.sh writes here)
    generated-expected/<p>/   what it should generate: the code that is built
                              and run
    changes.txt               what generated-expected adds, and why
    run.sh                    builds and runs every platform
    expected.txt              lines the output must contain
    prints.txt                what each output line means (PRINT=1)
```

Built files never go into these folders: `run.sh` builds in
`<test>/.work/build/<platform>` and `gen.sh` runs the transpiler in
`<test>/.work/gen` (both git-ignored).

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
| `smp_start` | start of the tasks | two tasks per core, the lower priority created first: the first task to begin on each core is its highest priority one, and the cores begin together (`BENCH 70`: the gap between the first tasks of the cores) |
| `smp_tasks_4cores` | tasks on cores, 4 cores | the Nexys A7 only: a task on each core passes a sequence through channels from core 0 to core 3, which checks the order; each task checks its core; on cores 1 and 3 a lower priority task created first must still begin after the ring task |
| `smp_mutex_4cores` | mutexes, 4 cores | the Nexys A7 only: an MrsP mutex with one user on each core (ceilings for 4 schedulers) and a Ceiling mutex created for core 3, which leaves Init on core 3 when it creates the MrsP one; each counter must reach its exact total, and on each core the first holder must run at that core's ceiling (`PASS 40`-`43`) |
| `smp_except_4cores` | quiesce, 4 cores | the Nexys A7 only: an exception on core 2 while cores 0, 1 and 3 log on their own: none of them may log after the exception (no `FAIL 999`), and at the end GRMON finds core 2 in `termina__exec__reboot` and the other three in `termina__rtems__exec__park` |
| `smp_route` | interrupts and timers on cores (steps 7 and 8) | a task on core 0 raises an interrupt routed to core 1 and one routed to core 0, 20 times: each handler checks its core, and each count must be exactly 20 (no other core took it); a timer on each core checks, from its handler, that it expires on that core (on the QEMU BSP of the Zynq, which ticks only on core 0, it expects core 0) |
| `smp_route_4cores` | interrupts and timers, 4 cores | the Nexys A7 only: `smp_route` with `irq_10` to `irq_13` routed to cores 3, 2, 1 and 0 and a timer on each core |
| `smp_icusw` | an ICU on 2 cores (all of the above) | `projects/icusw_demo` with more PUS services: core 0 receives (interrupt) and executes the TCs, core 1 samples, monitors, reports and sends the TMs. A ground task sends 11 TCs at fixed times (`lib/uplink.fin`): accepted and rejected ones (PUS 1), TC(17,1), housekeeping on/off and interval (PUS 3), monitoring on/off (PUS 12). The ground checks every verification report, the housekeeping reports against the TCs completed before them, the limit events (PUS 5), and that no TM is lost |
| `smp_icusw_4cores` | the ICU on 4 cores | the Nexys A7 only: `smp_icusw` with one job per core: TCs (0), housekeeping (1), TM downlink (2), the ground (3) |

## Running

The easy way is `test.sh`. Without arguments it is a menu: the tests with a
number, the current settings, and a prompt. Type the tests to run (`3`,
`1 4 7`, `2-5`, `a`), or `s` and setting letters in any order to switch
them on or off (`s bpd` = board, print, debug; `s20` = 20 s; `s c` = all
off); after each run the menu comes back with the same settings. The
letters: `b` board, `p` print, `t` trace, `d` debug, `g` gdb, `o` -O0, `m` mute,
`n`/`y` only the LEON3 (nx7) or the Zynq (pyn) build, `r` reprogram before the next run, `e` reprogram and
retry on a board error. The options below set the same things from the
command line, and tests given as arguments run once, with no menu.

```sh
./test.sh                          # pick from the list: 3, 1 4 7, 2-5 or a (all)
./test.sh -nx7 -p smp_route        # LEON3 only, with what each line means
./test.sh -b -p 12                 # test 12 on the Nexys A7
./test.sh -d -b smp_route          # load it on the board and stop at the GRMON prompt
./test.sh -a                       # every test
```

| Option | |
| --- | --- |
| `-nx7`, `-pyn` | only the LEON3 build (the Nexys A7 platform of the test: `nx7`, `nx7_2c` or `nx7_4c` in the lists) or only the Zynq one (`rtems6-zynq7000-pynqz2_2c`, `pyn_2c`) |
| `-b` | LEON3 on the Nexys A7 through GRMON instead of TSIM (the Zynq builds stay on QEMU) |
| `-p` | after each run, what each line means, with notes of key moments (see Seeing what happens) |
| `-t` | with the trace of the OSAL paths (see Tracing the OSAL paths) |
| `-d` | debug one test by hand: it is built and loaded, stopped, in the TSIM console, at the GRMON prompt (`-b`) or in QEMU waiting for GDB; it prints the commands to start with. For `smp_fatal` it asks which case |
| `-g` | with `-d`: TSIM or GRMON wait for GDB instead |
| `-O0` | build with `-O0 -g3`, easier to step |
| `-m` | mute: the test helpers print nothing and take no lock (no `PASS`, `LOG`, `DONE`), so that stepping meets no printing code; turns `-p` and `-t` off. A run is reported as `RAN`, not checked |
| `-s <s>` | run time in seconds instead of the test's own |
| `-r` | reprogram the FPGA over JTAG first: a hard reset of the board, also when it has the right bitstream |
| `-R` | when GRMON cannot use the board, reprogram it and run the test again |
| `-l`, `-h` | list the tests, help |

`-b`, `-r` and `-R` need `local.conf`, which git ignores: copy
`local.conf.example` and set where `prog.sh` and Vivado are, and
`BOARD_DESIGNS`. Each Nexys A7 platform is tied to a bitstream, its name
without the OS (`rtems5-leon3sfmp-nexysa7_2c` -> `leon3sfmp-nexysa7_2c`), and
`BOARD_DESIGNS` says which design of the programming tools holds it. With
`-b`, before each test `test.sh` loads the design of the test's platform if
the board has another one: it remembers the last design it loaded in
`.board_design` (git ignores it; after a power cycle, delete it). A board
error (GRMON cannot read the design, or the memory calibration fails) is
reported as `[board error]` and needs a reprogram.

Each test also runs on its own:

```sh
./smp_irq_lock/run.sh                           # one test, every platform
./smp_irq_lock/run.sh rtems6-zynq7000-pynqz2_2c # one test, one platform
./run_all.sh                                    # all of them
```

Each `run.sh` lists its platforms, the number of simulated processors and the
run time in its first lines. The output is in
`<test>/run-<platform>-<n>cpu.log`; a test passes when there is no `FAIL`
line and every line of `expected.txt` is there (a run may name another file,
as `smp_boot` does for its run with a core missing).

The number of cores an application is built for is the one of its platform:
`CORES_NUM` of `platform/<platform>/include/platform.h`, which also decides
the board support package (SMP or not). The simulated processors are the same
number unless a test's `run.sh` sets `CPUS`, which may differ on purpose. `FROM=current ./<test>/run.sh` builds `generated-current` instead,
to run what the installed transpiler really generates.

| Platform | Runs on | Needs |
| --- | --- | --- |
| `rtems5-leon3sf-nexysa7`, `rtems5-leon3sfmp-nexysa7_2c` | TSIM, simulated time | `tsim-leon3` in the `PATH` (or `TSIM=`) |
| `rtems6-zynq7000-pynqz2_2c` | QEMU `xilinx-zynq-a9`, real time | QEMU 9.1 or later at `/opt/qemu` (or `QEMU=`); the `xilinx_zynq_a9_qemu` BSP in `/opt/rtems/6` |
| `rtems5-leon3sf*-nexysa7*` with `BOARD=1` | the Nexys A7 through GRMON, real time, with the bitstream of the platform | the board on USB (`grmon -digilent`), and no other GRMON running |

`BOARD=1` runs the LEON3 build on the board instead of TSIM, for any test
(`BOARD=1 ./run_all.sh` too; the Zynq builds still run on QEMU). It resets the
memory delays and calibrates them (`ddr2delay reset`, `ddr2delay scan`) before
each load, and stops GRMON when the run time is over: at least 30 s, since
the calibration and the load take about 20. The `_4cores` tests need
it: TSIM runs at most 2 processors and QEMU's Zynq 2, so without `BOARD=1`
they print `SKIPPED`. Two checks exist only on TSIM and print `SKIPPED` with
`BOARD=1`: `smp_boot` with a core missing (the board always has its 4) and
`smp_fatal`, whose end is read from TSIM (on the board, `./trace.sh board`). The board's UART is slow: a test whose tasks print a lot
between timer ticks can overrun its timers there and not on TSIM.

On QEMU the test is built with the `xilinx_zynq_a9_qemu` board support
package instead of the PYNQ-Z2 one (`RTEMS6_BSP_BASE=`, see
`platform/rtems6-zynq7000-pynqz2_2c/platform.mk`): same processor and flags, but
the clocks and memory of the emulated board. QEMU older than 9.1 emulates a
single core.

## Tracing the OSAL paths

```sh
./smp_mutex/run.sh -debug                    # one test, every platform
./run_all.sh -debug                          # all of them
TRACE_BUDGET=50 ./smp_irq_lock_2cores/run.sh -debug rtems5-leon3sfmp-nexysa7_2c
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
| `core_run` | Init running something on a core through its helper (a Ceiling mutex, a timer, a task start), and how long it took |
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

## Seeing what happens

```sh
PRINT=1 ./smp_route/run.sh                    # one test
PRINT=1 ./run_all.sh                          # all of them
PRINT=1 BOARD=1 ./smp_route_4cores/run.sh     # on the Nexys A7
```

`PRINT=1` prints, after each run, the output of the test with what each line
means, also kept in `<test>/print-<platform>-<n>cpu.log`:

```
PASS 62                          irq_core_1_handler ran on core 1: the interrupt was routed there
NOTE 1 2 c0 t=41ms               raiser_task raised both test interrupts, round 2 of 20
```

- The meanings come from `<test>/prints.txt`, one line per output line
  (`PASS <tag> <text>`, `LOG <tag> <text>` with `{v}` for the value, ...,
  and `ABOUT` lines for the heading). `common/explain.sh <prints.txt> <log>`
  does the same on any run log.
- `NOTE <tag> <value> c<core> t=<ms>` lines mark moments that have no check
  (a round done, an interrupt taken). The Termina sources call
  `test_note(tag, value)`; it prints only with `PRINT=1`, and only the first
  3 times per tag (`PRINT_BUDGET=<n>` changes it).
- Timing: the program prints only the short lines, never the explanations.
  With `PRINT=1` on RTEMS every line of the helpers goes to a ring in memory
  and the idle thread of each core prints it, so no task or handler waits for
  the UART (on the board a line takes about 6 ms, and printing them at once
  made `smp_route_4cores` overrun its timers). A busy core prints nothing, so
  lines may show up late; `t=` is when the note happened. From the exception
  handling on, the lines print at once again.
- Without `PRINT`, `test_note` does nothing and the output is as before.

## Running a test by hand

```sh
./console.sh smp_mutex                         # LEON3, console of TSIM
./console.sh -O0 smp_mutex rtems6-zynq7000-pynqz2_2c
./console.sh -gdb -debug smp_except rtems5-leon3sfmp-nexysa7_2c 2
```

`console.sh [-debug] [-gdb] [-O0] <test> [<platform>] [<cpus>]` builds the
test as its `run.sh` does, then starts the simulator in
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

`./test.sh -d` does the same, also on the board (`-b`: GRMON prompt), with
the compiler and linker options of the test's `run.sh`.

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

## The generated code

`termina/` is the application as it will be written once Termina knows
cores: `#[core(n)]` on each task and on each handler of an interrupt or a
timer (a separate attribute: today's transpiler accepts it and ignores it).
The number of cores is not in the sources: it is the one of the platform
`termina.yaml` names. Today's transpiler does not know the platforms with
the cores in the name (`rtems5-leon3sfmp-nexysa7_2c`,
`rtems5-leon3sfmp-nexysa7_4c`, `rtems6-zynq7000-pynqz2_2c`): `gen.sh` gives
it `rtems5-leon3sf-nexysa7` or `rtems6-zynq7000-pynqz2` in their place, as
`common/transpiler-platforms` says, so the platform of the `Makefile` is one
more line it must learn. From it:

- `generated-current/<platform>` is what the installed transpiler generates.
  Only `gen.sh` writes it.
- `generated-expected/<platform>` is what the transpiler should generate: the
  same files plus what SMP needs (cores, mutex protocols, irq lock ids, core
  tables) and the platform's name. It is what `run.sh` builds, and it is edited by hand.
- `changes.txt` explains each difference between the two.

```sh
./gen.sh diff smp_route         # what the transpiler does not generate yet
./gen.sh diff -q smp_route      # only the files (config.h, main.c, Makefile)
./gen.sh update smp_route       # after editing termina/ or a new transpiler
./gen.sh check smp_route        # 0 only when both are the same
```

`gen.sh update` runs the transpiler on a copy of `termina/` into
`generated-current`, and carries what changed into `generated-expected` with
a three-way merge (`git merge-file`), so the SMP additions stay. When a
change touches lines that `generated-expected` also changed, it leaves
`<<<<<<<` markers in that file and exits 1: fix the file by hand, then run
the test.

When the transpiler supports SMP: `./gen.sh update <test>` for every test,
then `./gen.sh check <test>` must succeed, and `FROM=current ./<test>/run.sh`
must pass. `generated-expected` can then seed the transpiler's golden tests.

## Adding a test

1. Copy a test folder and rename it; change `name:` in every
   `termina/<platform>/termina.yaml`; its platform decides the number of
   cores (a 2-core test uses `rtems5-leon3sfmp-nexysa7_2c`).
2. Write the Termina modules in `termina/src` (`src/lib/test.fin` is a link to
   `common/test.fin`) and the application in each `termina/<platform>/app`,
   with `#[core(n)]` on the tasks and handlers. Raise interrupts with
   `test_raise_irq(n)`: test interrupt `n` is `irq_<10+n>` on LEON3 and
   `fpga_<n>_irq` on Zynq.
3. Remove `generated-current` and `generated-expected` and run
   `./gen.sh update <test>`: `generated-expected` starts as a copy of
   `generated-current`. Edit `generated-expected` with what SMP needs (the
   other tests show how) and write `changes.txt`.
4. Write `expected.txt` and adjust the first lines of `run.sh`.
5. Write `prints.txt`: what each output line means (see Seeing what happens).

## Output of the helpers

| Line | Printed by |
| --- | --- |
| `PASS <tag>` / `FAIL <tag> ...` | `test_check`, `test_expect_core` |
| `LOG <tag> <value>` | `test_log` |
| `LOG 910 <source>`, `LOG 911 <code>` | a kernel failure, in tests linked with `--wrap=termina__except__kernel_failure` |
| `DONE <id>` | `test_done` |
| `NOTE <tag> <value> c<core> t=<ms>` | `test_note`, only with `PRINT=1` |
| `LOST <n> lines` | with `PRINT=1`, the ring was full and lines were dropped |

The full list of helpers is in `common/test.fin`.
