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
# The holder runs at the ceiling of its core (test_support.c, TEST_CEILINGS)
TEST_CFLAGS="-DTEST_CEILINGS"
TEST_LDFLAGS="-Wl,--wrap=termina__os__mutex__lock"

export TEST_DIR TRACE PLATFORM CPUS SECONDS BOARD TEST_CFLAGS TEST_LDFLAGS
"$TEST_DIR/../common/run_test.sh"
