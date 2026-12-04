#!/bin/sh
# Builds a test against this OSAL, runs it and checks its output. The code
# built is generated-expected/<platform> (FROM=current: generated-current,
# see ../gen.sh), copied to .work/build/<platform>. Called by the run.sh of
# each test, once per platform, with:
#
#   TEST_DIR   folder of the test
#   PLATFORM   OSAL platform to build for (e.g. rtems5-leon3sfmp-nexysa7_2c)
#   CPUS       processors simulated by TSIM or QEMU (default: the cores of
#              the platform, CORES_NUM of its platform.h)
#   SECONDS    run time: simulated on TSIM, real on QEMU and posix-gcc
#   TEST_SECONDS  overrides SECONDS (./test.sh -s)
#   EXPECTED   file of expected lines, in TEST_DIR (default expected.txt)
#   TRACE      1 to build with the trace of test_support.c (run.sh -debug):
#              the TRACE lines also go to TEST_DIR/trace-<platform>-<CPUS>cpu.log
#   TRACE_BUDGET  lines printed per frequent event and core (default 10)
#   PRINT      1 to build with the notes of key moments (test_note) and, after
#              the run, print the output of the test with what each line
#              means (TEST_DIR/prints.txt); also kept in
#              TEST_DIR/print-<platform>-<CPUS>cpu.log
#   PRINT_BUDGET  notes printed per tag (default 3)
#   MUTE       1 to build the helpers silent (-DTEST_SILENT): they print
#              nothing and take no lock, for stepping through the program
#              (./test.sh -m). Turns TRACE and PRINT off; a run is not checked
#   TRACE_WAIT_NS a lock taken after longer than this counts as a wait
#                 (default 10000)
#   CONSOLE    1 to start the simulator stopped, in this terminal, instead of
#              running and checking the test (../console.sh)
#   GDB        with CONSOLE on LEON3: wait for GDB on port GDB_PORT (default
#              1234) instead of opening the console of TSIM (QEMU always
#              waits for GDB)
#   PROFILE    debug to build with -O0 -g3 instead of the profile of the
#              generated Makefile
#   SPARC_GDB  the GDB the console mode suggests for LEON3 (default RCC's)
#   OSAL_DIR   the OSAL to build against (default the one holding smp_tests)
#   TEST_CFLAGS  more options for the compiler
#   TEST_LDFLAGS more options for the linker
#   TSIM_AFTER   TSIM commands run after the test, one per line, with their
#                output in the run log
#   GRMON        the GRMON command (default: grmon -digilent -u -nb)
#   BOARD        1 to run a LEON3 build on the Nexys A7 through GRMON instead
#                of TSIM, for SECONDS of real time but at least 30 s, which
#                the memory calibration and the load take most of (the board
#                has 4 cores; TSIM runs at most 2). Only one GRMON can use the
#                board
#
# The test passes when the output has no FAIL line and contains every line of
# TEST_DIR/$EXPECTED; its BENCH lines are printed, not checked. Build and run
# logs go to TEST_DIR/build-<platform>.log and TEST_DIR/run-<platform>-<CPUS>cpu.log.
#
# The number of cores the application is built for is the one of its platform
# (CORES_NUM of platform/<platform>/include/platform.h), not set here. CPUS may
# differ from it, to check what happens when a core is missing.
#
# Simulators, overridable with these variables:
#   TSIM         tsim-leon3, for the rtems5-* platforms. It may carry a
#                prefix, e.g. TSIM="faketime 2026-10-20 tsim-leon3"
#   QEMU         /opt/qemu/bin/qemu-system-arm, for the rtems6-* platforms
#                (QEMU 9.1 or later: older ones emulate one Zynq core only)
#   RTEMS6_BSP_BASE  xilinx_zynq_a9_qemu, the board support package QEMU runs
#                    instead of the one of the board (_smp is added: the
#                    platform has two cores)

set -eu

COMMON_DIR=$(cd "$(dirname "$0")" && pwd)
GRMON=${GRMON:-grmon -digilent -u -nb}
SECONDS=${TEST_SECONDS:-$SECONDS}
OSAL_DIR=${OSAL_DIR:-$(cd "$(dirname "$0")/../.." && pwd)}
TSIM=${TSIM:-tsim-leon3}
QEMU=${QEMU:-/opt/qemu/bin/qemu-system-arm}
RTEMS6_BSP_BASE=${RTEMS6_BSP_BASE:-xilinx_zynq_a9_qemu}
EXPECTED=${EXPECTED:-expected.txt}
# The cores of the platform, unless the test asks for other processors
CPUS=${CPUS:-$(sed -n 's/^#define CORES_NUM \([0-9]*\)U.*/\1/p' \
    "$OSAL_DIR/platform/$PLATFORM/include/platform.h")}
TRACE=${TRACE:-}
PRINT=${PRINT:-}
MUTE=${MUTE:-}
if [ -n "$MUTE" ]; then
    # The trace and the notes print through the helpers, and add their code
    TRACE=
    PRINT=
fi

# The OSAL functions the trace wraps (see test_support.c). The platforms only
# append to CFLAGS and LDFLAGS, so the values given here through the
# environment reach the compiler and the linker.
TRACE_WRAPS="termina__os__task__init termina__rtems__task__move_self
             termina__os__mutex__init termina__os__irq_lock__init
             termina__resource__lock termina__resource__unlock
             termina__os__irq_lock termina__os__irq_unlock
             termina__os__mutex__lock termina__os__mutex__unlock
             termina__os__exec__quiesce termina__rtems__exec__park
             termina__rtems__except__fatal_extension"

name="$(basename "$TEST_DIR") $PLATFORM"
FROM=${FROM:-expected}
app=$TEST_DIR/.work/build/$PLATFORM
build_log=$TEST_DIR/build-$PLATFORM.log
run_log=$TEST_DIR/run-$PLATFORM-${CPUS}cpu.log
trace_log=$TEST_DIR/trace-$PLATFORM-${CPUS}cpu.log
print_log=$TEST_DIR/print-$PLATFORM-${CPUS}cpu.log

trace_cflags=
trace_ldflags=
if [ -n "$TRACE" ]; then
    trace_cflags="-DTEST_TRACE${TRACE_BUDGET:+ -DTEST_TRACE_BUDGET=${TRACE_BUDGET}U}${TRACE_WAIT_NS:+ -DTEST_TRACE_WAIT_NS=${TRACE_WAIT_NS}U}"
    for w in $TRACE_WRAPS; do
        trace_ldflags="$trace_ldflags -Wl,--wrap=$w"
    done
fi

# The notes are short and limited to PRINT_BUDGET per tag, the idle thread
# prints them, and their explanations are attached after the run: the slow
# UART changes the timing of the tasks and handlers as little as possible
if [ -n "$MUTE" ]; then
    trace_cflags="$trace_cflags -DTEST_SILENT"
fi

if [ -n "$PRINT" ]; then
    trace_cflags="$trace_cflags -DTEST_NOTES${PRINT_BUDGET:+ -DTEST_NOTE_BUDGET=${PRINT_BUDGET}U}"
    # The idle thread of each core prints the notes (test_support.c)
    case $PLATFORM in
        rtems5*) trace_ldflags="$trace_ldflags -Wl,--wrap=bsp_idle_thread" ;;
        rtems6*) trace_ldflags="$trace_ldflags -Wl,--wrap=_CPU_Thread_Idle_body" ;;
    esac
fi

# Never built in place: the generated folders hold only what the transpiler
# writes (or should write)
if [ ! -d "$TEST_DIR/generated-$FROM/$PLATFORM" ]; then
    echo "[$name] no generated-$FROM/$PLATFORM (./gen.sh update $(basename "$TEST_DIR"))"
    exit 1
fi
rm -rf "$app"
mkdir -p "$(dirname "$app")"
cp -R "$TEST_DIR/generated-$FROM/$PLATFORM" "$app"
cp "$COMMON_DIR/test_support.c" "$app/"
echo "[$name] from generated-$FROM/$PLATFORM"

echo "[$name] building ${app#$TEST_DIR/}${TRACE:+ with the trace}${MUTE:+, muted}"
if ! CFLAGS="$trace_cflags ${TEST_CFLAGS:-}" LDFLAGS="$trace_ldflags ${TEST_LDFLAGS:-}" \
        make -s -C "$app" PLATFORM="$PLATFORM" TERMINA_OSAL_DIR="$OSAL_DIR" \
        RTEMS6_BSP_BASE="$RTEMS6_BSP_BASE" ${PROFILE:+TERMINA_PROFILE=$PROFILE} \
        > "$build_log" 2>&1; then
    tail -30 "$build_log"
    echo "[$name] BUILD FAILED (log: $build_log)"
    exit 1
fi

# The generated Makefile names the binary after the project
bin=$app/bin/$(sed -n 's/^PROJECT_NAME:=//p' "$app/Makefile")

# Only the LEON3 build runs on the board: the others stay on their simulator
case $PLATFORM in
    rtems5*) ;;
    *) BOARD= ;;
esac

# Board: the memory calibration (common/nx7/delay.tcl), in a GRMON session of
# its own before each load. A GRMON that cannot read the design, or a failed
# calibration, means the board needs a hard reset: "[board error]" lets
# ./test.sh -R reprogram it and try again
board_delay() {
    delay_log=$TEST_DIR/delay-$PLATFORM.log
    $GRMON -c "$COMMON_DIR/nx7/delay.tcl" < /dev/null > "$delay_log" 2>&1 || true
    if grep -qE 'does not support this hardware design|Calibration failed|No cables found|AMBA plug&play not found' "$delay_log"; then
        echo "[$name] [board error] GRMON cannot use the board ($(grep -aoE 'does not support this hardware design|Calibration failed|No cables found|AMBA plug&play not found' "$delay_log" | head -1)); reprogram it: ./test.sh -r (log: $delay_log)"
        exit 1
    fi
}

# Console mode: the simulator, stopped, in this terminal; nothing is checked
if [ -n "${CONSOLE:-}" ]; then
    port=${GDB_PORT:-1234}
    case ${BOARD:+board-}$PLATFORM in
        board-rtems5*)
            board_delay
            cmds=$TEST_DIR/grmon-console.tcl
            printf 'load %s\nverify %s\n' "$bin" "$bin" > "$cmds"
            if [ -n "${GDB:-}" ]; then
                echo "[$name] the Nexys A7, the program loaded and verified; GRMON waits for GDB on port $port. In another terminal:"
                echo "    ${SPARC_GDB:-/opt/rcc/bin/sparc-gaisler-rtems5-gdb} $bin"
                echo "    (gdb) target extended-remote :$port"
                echo "    (gdb) break termina__app__init"
                echo "    (gdb) continue"
                $GRMON -gdb "$port" -c "$cmds" || true
            else
                echo "[$name] the Nexys A7, the program loaded and verified. At the grmon> prompt:"
                echo "    bp termina__app__init       breakpoint at a function or address (bp: list them)"
                echo "    run                         start the program from its entry point"
                echo "    cont / step                 continue / one instruction"
                echo "    bt / reg / inst             call stack / registers / last instructions"
                echo "    cpu / cpu active 1          list the cores / select core 1"
                echo "    Ctrl-C                      stop the running program; quit leaves GRMON"
                $GRMON -c "$cmds" || true
            fi
            rm -f "$cmds"
            ;;
        rtems5*)
            if [ -n "${GDB:-}" ]; then
                echo "[$name] TSIM waits for GDB on port $port, $CPUS processor(s). In another terminal:"
                echo "    ${SPARC_GDB:-/opt/rcc/bin/sparc-gaisler-rtems5-gdb} $bin"
                echo "    (RCC's GDB needs libncursesw.so.5; without it, gdb-multiarch works too)"
                echo "    (gdb) target extended-remote :$port"
                echo "    (gdb) load"
                echo "    (gdb) break termina__app__init"
                echo "    (gdb) continue"
                $TSIM -numcpus "$CPUS" -gdb "$port" || true
            else
                cmds=$TEST_DIR/tsim.cmds
                printf 'load %s\n' "$bin" > "$cmds"
                echo "[$name] TSIM, $CPUS processor(s), the program loaded and stopped. At the tsim> prompt:"
                echo "    bp termina__app__init       breakpoint at a function or address (bp: list them)"
                echo "    run                         start the program from its entry point"
                echo "    cont / step                 continue / execute one instruction"
                echo "    bt / reg / hist             call stack / registers / last instructions"
                echo "    cpu / cpu 1                 list the cores / select core 1"
                echo "    help / quit                 all commands / leave"
                $TSIM -numcpus "$CPUS" -c "$cmds" || true
                rm -f "$cmds"
            fi
            ;;
        board-*|rtems6*)
            echo "[$name] QEMU, $CPUS processor(s), the program loaded and stopped at reset,"
            echo "waiting for GDB on port $port. The console of the application is this"
            echo "terminal (Ctrl-a x quits QEMU). In another terminal:"
            echo "    /opt/rtems/6/bin/arm-rtems6-gdb $bin"
            echo "    (gdb) target remote :$port"
            echo "    (gdb) break termina__app__init"
            echo "    (gdb) continue"
            echo "    (gdb) info threads          one thread per core: thread 2 is core 1"
            "$QEMU" -M xilinx-zynq-a9 -m 256M -smp "$CPUS" -nographic -no-reboot \
                -net none -serial null -serial mon:stdio -kernel "$bin" \
                -S -gdb tcp::"$port" || true
            ;;
        *)
            echo "[$name] a native program: debug it with gdb $bin"
            ;;
    esac
    exit 0
fi

case ${BOARD:+board-}$PLATFORM in
    board-rtems5*)
        # The board runs every core it has; the program uses as many as its
        # configuration says. The load and the verify take about 10 s of the
        # run time, so the run times sized for TSIM are too short here
        if [ "$SECONDS" -lt 30 ]; then
            SECONDS=30
        fi
        echo "[$name] running on the Nexys A7 through GRMON, $SECONDS s"
        board_delay
        cmds=$TEST_DIR/grmon.tcl
        printf 'load %s\nverify %s\nrun\nquit\n' "$bin" "$bin" > "$cmds"
        # The program never ends by itself: GRMON is stopped after the time.
        # --foreground and < /dev/null: from a terminal, GRMON would otherwise
        # be stopped (SIGTTIN) when it reads the terminal, right after the
        # verify, and print nothing more
        timeout --foreground -s KILL "$SECONDS" $GRMON -c "$cmds" < /dev/null > "$run_log" 2>&1 || true
        rm -f "$cmds"
        if grep -qE 'does not support this hardware design|No cables found' "$run_log"; then
            echo "[$name] [board error] GRMON cannot use the board; reprogram it: ./test.sh -r (log: $run_log)"
            exit 1
        fi
        if grep -q 'Verify error' "$run_log"; then
            echo "[$name] the board memory does not hold the program (log: $run_log)"
            exit 1
        fi
        ;;
    rtems5*)
        echo "[$name] running on TSIM, $CPUS processor(s), $SECONDS s"
        cmds=$TEST_DIR/tsim.cmds
        printf 'load %s\nrun 0x40000000 %s s\n%s\nquit\n' "$bin" "$SECONDS" "${TSIM_AFTER:-}" > "$cmds"
        $TSIM -numcpus "$CPUS" -c "$cmds" > "$run_log" 2>&1 || true
        rm -f "$cmds"
        ;;
    rtems6*)
        # The console of the BSP is the second UART of the Zynq
        echo "[$name] running on QEMU, $CPUS processor(s), $SECONDS s"
        # QEMU stops by itself when the program resets the board (-no-reboot):
        # status 0, 124 when the run time is over
        qemu_status=0
        timeout "$SECONDS" "$QEMU" -M xilinx-zynq-a9 -m 256M -smp "$CPUS" \
            -display none -monitor none -no-reboot -net none \
            -serial null -serial stdio -kernel "$bin" \
            < /dev/null > "$run_log" 2>&1 || qemu_status=$?
        echo "QEMU status $qemu_status" >> "$run_log"
        ;;
    *)
        echo "[$name] running natively for $SECONDS s"
        timeout "$SECONDS" "$bin" > "$run_log" 2>&1 || true
        ;;
esac

if [ -n "$MUTE" ]; then
    echo "[$name] RAN muted: the test prints nothing, so it is not checked (log: $run_log)"
    exit 0
fi

if [ -n "$TRACE" ]; then
    tr -d '\r' < "$run_log" | grep '^TRACE ' > "$trace_log" || true
    echo "[$name] trace: $trace_log ($(wc -l < "$trace_log") lines)"
fi

if [ -n "$PRINT" ]; then
    "$COMMON_DIR/explain.sh" "$TEST_DIR/prints.txt" "$run_log" > "$print_log"
    echo "[$name] what happened (also in $print_log):"
    sed 's/^/    /' "$print_log"
fi

# Timings of test_bench_* (smp_mutex_ceiling), shown as they are
tr -d '\r' < "$run_log" | grep '^BENCH ' | sed "s/^/[$name] /" || true

# Lines of the test protocol only, without the carriage returns of the console
result=$(tr -d '\r' < "$run_log" | grep -E '^(PASS|FAIL|LOG|DONE) ' || true)

ok=1
if printf '%s\n' "$result" | grep -q '^FAIL '; then
    printf '%s\n' "$result" | grep '^FAIL ' | sort | uniq -c | head -10
    ok=0
fi
while IFS= read -r line; do
    case $line in ''|'#'*) continue ;; esac
    if ! printf '%s\n' "$result" | grep -qxF "$line"; then
        echo "[$name] missing: $line"
        ok=0
    fi
done < "$TEST_DIR/$EXPECTED"

if [ $ok -eq 1 ]; then
    echo "[$name] PASSED"
else
    echo "[$name] FAILED (log: $run_log)"
    exit 1
fi
