#!/bin/sh
# ./console.sh [-debug] [-gdb] [-O0] <test> [<platform>] [<cpus>]
#
# Applies the patches of <test>, builds it as its run.sh does, and starts the
# simulator in this terminal with the program loaded and stopped, so that you
# can set breakpoints and run it by hand. Nothing is checked.
#
#   -debug     with the trace of the OSAL paths (as run.sh -debug)
#   -gdb       LEON3: wait for GDB instead of opening the console of TSIM
#              (QEMU always waits for GDB)
#   -O0        build with -O0 -g3 (TERMINA_PROFILE=debug), easier to step
#   <platform> default: the first of the PLATFORMS of the test's run.sh
#   <cpus>     default: the CPUS of the test's run.sh, or 2
#
# TSIM, QEMU, GDB_PORT (1234), RTEMS6_BSP_BASE: as in common/run_test.sh.
set -eu
HERE=$(cd "$(dirname "$0")" && pwd)

usage() {
    sed -n '2,15s/^# \{0,1\}//p' "$0"
    exit 2
}

TRACE=
GDB=
PROFILE=
while [ $# -gt 0 ]; do
    case $1 in
        -debug) TRACE=1 ;;
        -gdb) GDB=1 ;;
        -O0) PROFILE=debug ;;
        -*) usage ;;
        *) break ;;
    esac
    shift
done
[ $# -ge 1 ] || usage

TEST_DIR=$HERE/${1%/}
[ -f "$TEST_DIR/run.sh" ] || { echo "no test $1 in $HERE" >&2; exit 2; }
PLATFORM=${2:-$(sed -n 's/^PLATFORMS="\([^ "]*\).*/\1/p' "$TEST_DIR/run.sh")}
CPUS=${3:-$(sed -n 's/^CPUS=\([0-9]*\)$/\1/p' "$TEST_DIR/run.sh")}
CPUS=${CPUS:-2}
SECONDS=0
CONSOLE=1

export TEST_DIR PLATFORM CPUS SECONDS CONSOLE TRACE GDB PROFILE
exec "$HERE/common/run_test.sh"
