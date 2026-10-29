#!/bin/sh
# Applies the patches of a test (smp_patch/patch.sh), builds the result
# (smp_patch/build/<platform>) against this OSAL, runs it and checks its
# output. Called by the run.sh of each test, once per platform, with:
#
#   TEST_DIR   folder of the test
#   PLATFORM   OSAL platform to build for (e.g. rtems5-leon3sf-nexysa7)
#   CPUS       processors simulated by TSIM or QEMU
#   SECONDS    run time: simulated on TSIM, real on QEMU and posix-gcc
#   EXPECTED   file of expected lines, in TEST_DIR (default expected.txt)
#
# The test passes when the output has no FAIL line and contains every line of
# TEST_DIR/$EXPECTED. Build and run logs go to TEST_DIR/build-<platform>.log
# and TEST_DIR/run-<platform>-<CPUS>cpu.log.
#
# The number of cores the application is built for is not set here: the
# (patched) generated Makefile sets TERMINA_CORES, as the transpiler will. So
# CPUS may differ from it, to check what happens when a core is missing.
#
# Simulators, overridable with these variables:
#   TSIM         tsim-leon3, for the rtems5-* platforms. It may carry a
#                prefix, e.g. TSIM="faketime 2026-10-20 tsim-leon3"
#   QEMU         /opt/qemu/bin/qemu-system-arm, for the rtems6-* platforms
#                (QEMU 9.1 or later: older ones emulate one Zynq core only)
#   RTEMS6_BSP_BASE  xilinx_zynq_a9_qemu, the board support package QEMU runs
#                    instead of the one of the board (_smp is added when
#                    TERMINA_CORES > 1)

set -eu

OSAL_DIR=$(cd "$(dirname "$0")/../.." && pwd)
TSIM=${TSIM:-tsim-leon3}
QEMU=${QEMU:-/opt/qemu/bin/qemu-system-arm}
RTEMS6_BSP_BASE=${RTEMS6_BSP_BASE:-xilinx_zynq_a9_qemu}
EXPECTED=${EXPECTED:-expected.txt}

name="$(basename "$TEST_DIR") $PLATFORM"
app=$TEST_DIR/smp_patch/build/$PLATFORM
build_log=$TEST_DIR/build-$PLATFORM.log
run_log=$TEST_DIR/run-$PLATFORM-${CPUS}cpu.log

echo "[$name] applying the patches"
"$TEST_DIR/smp_patch/patch.sh" "$PLATFORM" > /dev/null

echo "[$name] building smp_patch/build/$PLATFORM"
if ! make -s -C "$app" PLATFORM="$PLATFORM" TERMINA_OSAL_DIR="$OSAL_DIR" \
        RTEMS6_BSP_BASE="$RTEMS6_BSP_BASE" > "$build_log" 2>&1; then
    tail -30 "$build_log"
    echo "[$name] BUILD FAILED (log: $build_log)"
    exit 1
fi

# The generated Makefile names the binary after the project
bin=$app/bin/$(sed -n 's/^PROJECT_NAME:=//p' "$app/Makefile")

case $PLATFORM in
    rtems5*)
        echo "[$name] running on TSIM, $CPUS processor(s), $SECONDS s"
        cmds=$TEST_DIR/tsim.cmds
        printf 'load %s\nrun 0x40000000 %s s\nquit\n' "$bin" "$SECONDS" > "$cmds"
        $TSIM -numcpus "$CPUS" -c "$cmds" > "$run_log" 2>&1 || true
        rm -f "$cmds"
        ;;
    rtems6*)
        # The console of the BSP is the second UART of the Zynq
        echo "[$name] running on QEMU, $CPUS processor(s), $SECONDS s"
        timeout "$SECONDS" "$QEMU" -M xilinx-zynq-a9 -m 256M -smp "$CPUS" \
            -display none -monitor none -no-reboot -net none \
            -serial null -serial stdio -kernel "$bin" \
            < /dev/null > "$run_log" 2>&1 || true
        ;;
    *)
        echo "[$name] running natively for $SECONDS s"
        timeout "$SECONDS" "$bin" > "$run_log" 2>&1 || true
        ;;
esac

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
