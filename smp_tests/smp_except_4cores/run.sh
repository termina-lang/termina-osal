#!/bin/sh
# BOARD=1 ./run.sh [-debug]  Applies the patches, builds
# smp_patch/build/rtems5-leon3sf-nexysa7 (4 cores) against this OSAL, runs it on
# the Nexys A7 through GRMON and checks expected.txt. 4 cores only exist on the
# board (TSIM runs at most 2, QEMU's Zynq 2), so without BOARD=1 the test is
# skipped.
TEST_DIR=$(cd "$(dirname "$0")" && pwd)
# -debug: build with the trace of the OSAL paths (common/test_support.c)
if [ "${1:-}" = "-debug" ]; then
    TRACE=1
    shift
fi
if [ -z "${BOARD:-}" ]; then
    echo "[$(basename "$TEST_DIR")] SKIPPED: 4 cores, only on the Nexys A7 (BOARD=1 ./run.sh)"
    exit 0
fi
TRACE=${TRACE:-}
PLATFORM=rtems5-leon3sf-nexysa7
CPUS=4
# Real time on the board, with the memory calibration and the load
SECONDS=30



export TEST_DIR TRACE PLATFORM CPUS SECONDS BOARD
failed=0
"$TEST_DIR/../common/run_test.sh" || failed=1
# How GRMON found the cores at the end: core 2 stopped in the reboot of
# Termina, the other three parked by the quiesce
log=$TEST_DIR/run-$PLATFORM-${CPUS}cpu.log
if ! tr -d '\r' < "$log" | grep -A2 'CPU 2: *Error mode' | grep -q '<termina__exec__reboot'; then
    echo "[smp_except_4cores] core 2 did not end in termina__exec__reboot"
    failed=1
fi
parked=$(tr -d '\r' < "$log" | grep -c '<termina__rtems__exec__park')
if [ "$parked" -ne 3 ]; then
    echo "[smp_except_4cores] $parked cores parked, 3 expected"
    failed=1
fi
[ "$failed" -ne 0 ] || echo "[smp_except_4cores] cores 0, 1 and 3 parked, core 2 in the reboot"
exit $failed
