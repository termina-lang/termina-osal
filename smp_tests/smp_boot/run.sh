#!/bin/sh
# ./run.sh [-debug] [<platform>]  Applies the patches, builds smp_patch/build/<platform>
# (2 cores) against this OSAL and runs it twice (TSIM for LEON3, QEMU for
# Zynq): with 2 processors it must boot (expected.txt), with 1 it must stop
# at boot because a core is missing (expected-missing-core.txt). Without a
# platform: every platform below.
TEST_DIR=$(cd "$(dirname "$0")" && pwd)
# -debug: build with the trace of the OSAL paths (common/test_support.c)
if [ "${1:-}" = "-debug" ]; then
    TRACE=1
    shift
fi
TRACE=${TRACE:-}
export TRACE
PLATFORMS="rtems5-leon3sf-nexysa7 rtems6-zynq7000-pynqz2"
SECONDS=3
export TEST_DIR SECONDS
failed=0
for PLATFORM in ${1:-$PLATFORMS}; do
    PLATFORM=$PLATFORM CPUS=2 EXPECTED=expected.txt \
        "$TEST_DIR/../common/run_test.sh" || failed=1
    # The Nexys A7 always has its 4 cores: no core can be missing there
    case ${BOARD:+board-}$PLATFORM in
        board-rtems5*)
            echo "[smp_boot $PLATFORM] SKIPPED with 1 processor: the board always has its cores"
            ;;
        *)
            PLATFORM=$PLATFORM CPUS=1 EXPECTED=expected-missing-core.txt \
                "$TEST_DIR/../common/run_test.sh" || failed=1
            ;;
    esac
done
exit $failed
