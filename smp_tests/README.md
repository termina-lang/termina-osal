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

On QEMU the test is built with the `xilinx_zynq_a9_qemu` board support
package instead of the PYNQ-Z2 one (`RTEMS6_BSP_BASE=`, see
`platform/rtems6-zynq7000-pynqz2/platform.mk`): same processor and flags, but
the clocks and memory of the emulated board. QEMU older than 9.1 emulates a
single core.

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
