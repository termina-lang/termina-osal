#!/bin/sh
# ./run.sh [<platform>]  Applies the patches, builds smp_patch/build/<platform>
# against this OSAL, runs it (TSIM for LEON3, QEMU for Zynq) and checks
# expected.txt. Without a platform: every platform below.
TEST_DIR=$(cd "$(dirname "$0")" && pwd)
PLATFORMS="rtems5-leon3sf-nexysa7 rtems6-zynq7000-pynqz2"
CPUS=1
SECONDS=5
export TEST_DIR CPUS SECONDS
failed=0
for PLATFORM in ${1:-$PLATFORMS}; do
    PLATFORM=$PLATFORM "$TEST_DIR/../common/run_test.sh" || failed=1
done
exit $failed
