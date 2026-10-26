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
    termina/                  the Termina application
      build/                  what today's transpiler generates (never edited)
    smp_patch/
      patches/                one patch per changed file:
                              patches/main.c.patch changes build/main.c
      changes.txt             what the patches change and why
      patch.sh                copies termina/build to build/ and applies patches/
      build/                  the result (not in git: patch.sh recreates it)
    tbuild.sh                 regenerates termina/build
    run.sh                    patches, builds smp_patch/build, runs it on TSIM
    expected.txt              lines the output must contain
```

## Tests

| Test | Feature | What it checks |
| --- | --- | --- |
| `smp_irq_lock` | locks (step 3) | a counter shared by two tasks and an interrupt handler, under an irq lock with an id; the total must be exact |

## Running

```sh
./smp_irq_lock/run.sh       # one test
./run_all.sh                # all of them
```

Each `run.sh` sets the platform, the number of simulated processors and the
run time in its first lines. The output is in `<test>/run.log`; a test passes
when there is no `FAIL` line and every line of `expected.txt` is there.

## Changing the patches

You never write a patch by hand:

1. `./smp_patch/patch.sh` to get `smp_patch/build` with the current patches.
2. Edit the files in `smp_patch/build`.
3. `./smp_patch/patch.sh save` writes `smp_patch/patches` from your edits.
4. Update `smp_patch/changes.txt`.

`patch.sh` (and so `run.sh`) refuses to recreate `smp_patch/build` while it
has edits that are not saved.

After changing the Termina sources, run `./tbuild.sh`, then `./run.sh`. If a
patch no longer applies, `patch` says which file: redo that change in
`smp_patch/build` and save again.

## Adding a test

1. Copy a test folder and rename it; change `name:` in `termina/termina.yaml`.
2. Write the Termina application in `termina/` (`src/lib/test.fin` is a link
   to `common/test.fin`), and run `./tbuild.sh`.
3. Empty `smp_patch/patches`, run `./smp_patch/patch.sh`, make the changes in
   `smp_patch/build`, run `./smp_patch/patch.sh save`, write `changes.txt`.
4. Write `expected.txt` and adjust the first lines of `run.sh`.

## Output of the helpers

| Line | Printed by |
| --- | --- |
| `PASS <tag>` / `FAIL <tag> ...` | `test_check`, `test_expect_core` |
| `LOG <tag> <value>` | `test_log` |
| `DONE <id>` | `test_done` |

The full list of helpers is in `common/test.fin`.
