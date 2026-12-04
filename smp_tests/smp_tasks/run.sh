#!/bin/sh
# ./run.sh [-debug] [<platform>]  Builds generated-expected/<platform>
# (2 cores) against this OSAL, runs it with 2 processors (TSIM for LEON3, QEMU
# for Zynq) and checks expected.txt. Without a platform: every platform below.
TEST_DIR=$(cd "$(dirname "$0")" && pwd)
# -debug: build with the trace of the OSAL paths (common/test_support.c)
if [ "${1:-}" = "-debug" ]; then
    TRACE=1
    shift
fi
TRACE=${TRACE:-}
export TRACE
PLATFORMS="rtems5-leon3sfmp-nexysa7_2c rtems6-zynq7000-pynqz2_2c"
CPUS=2
SECONDS=5
export TEST_DIR CPUS SECONDS
failed=0
for PLATFORM in ${1:-$PLATFORMS}; do
    PLATFORM=$PLATFORM "$TEST_DIR/../common/run_test.sh" || failed=1
done
exit $failed
