#!/bin/sh
# ./run.sh [-debug] [<platform> [<case>...]]  Builds smp_fatal once per case,
# always with the trace (so -debug changes nothing), and checks that the system
# ends as RTEMS would. Without a platform: every platform below. CPUS=1 for a
# single-core copy of the test.
#
# What is checked in each case:
#   - the handler ran as the case expects, never twice (PASS 52);
#   - the fatal extension got the expected source and code (LOG 920, 921) and
#     the expected number of passes (LOG 922);
#   - the BSP finished: "fatal source" and "fatal code" on Zynq; on LEON3 the
#     cause in What_happened, error mode, and core 1 powered down.
TEST_DIR=$(cd "$(dirname "$0")" && pwd)
PLATFORMS="rtems5-leon3sf-nexysa7 rtems6-zynq7000-pynqz2"
CPUS=${CPUS:-2}
SECONDS=5
TRACE=1
TSIM_AFTER='cpu 0
reg
cpu 1
reg
mem _Internal_errors_What_happened 8'
EXPECTED=expected-case.tmp
export TEST_DIR CPUS SECONDS TRACE TSIM_AFTER EXPECTED

# source, code, passes: what the fatal extension must get, - for "not exact".
# core1: down when core 1 must end powered down. "any" when the case cannot
# tell: with two failures core 1 may park, a debug stop ends through a trap, and
# without a quiesce (11) RTEMS 5 asks the shutdown right before halting, so TSIM
# stops core 1 on its way there.
# case name       source code passes handler  core1
CASES='
1  termina        4      10   1      yes      down
2  trap           9      -    2      yes      down
3  kernel         0      5    2      yes      down
4  stack          4      14   1      yes      down
5  handler_fault  4      10   2      once     down
6  no_handler     4      10   1      no       down
7  both_termina   4      -    -      yes      any
8  both_kernel    0      -    -      yes      any
9  init_failure   4      0    1      no       down
10 debug_stop     9      -    1      yes      any
11 exit           5      3    1      no       any
'

failed=0

fail() {
    echo "[smp_fatal $PLATFORM case $name] $1"
    bad=1
}

# BSP end of the case, from the run log
check_end() {
    log=$TEST_DIR/run-$PLATFORM-${CPUS}cpu.log
    want_source=$(printf '%08x' "$source")
    case $PLATFORM in
        rtems5*)
            grep -q 'IU in error mode' "$log" || fail "core 0 is not in error mode"
            line=$(grep -E '^ *0x[0-9a-f]+ +[0-9a-f]{8} +[0-9a-f]{8}' "$log" | tail -1)
            set -- $line
            [ "$2" = "$want_source" ] || fail "What_happened source: $2"
            if [ "$code" != "-" ]; then
                [ "$3" = "$(printf '%08x' "$code")" ] || fail "What_happened code: $3"
            fi
            # The power-down instruction with every interrupt masked: the
            # idle thread runs the same instruction, with level 0
            if [ "$core1" = down ]; then
                state=$(grep -E '^ +(psr|pc):' "$log" | sed -n '3,4p')
                printf '%s\n' "$state" | grep -q 'asr19' \
                    && printf '%s\n' "$state" | grep -qE 'psr: [0-9a-f]{5}f' \
                    || fail "core 1 is not powered down"
            fi
            ;;
        *)
            tr -d '\r' < "$log" | grep -qE "^(fatal|exit) source: $source " \
                || fail "no fatal source $source"
            if [ "$code" != "-" ]; then
                tr -d '\r' < "$log" | grep -qE "^(fatal|exit) code: $code " \
                    || fail "no fatal code $code"
            fi
            ;;
    esac
}

[ "${1:-}" != "-debug" ] || shift
only=${1:-$PLATFORMS}
[ $# -eq 0 ] || shift

for PLATFORM in $only; do
    export PLATFORM
    while read -r n name source code passes handler core1; do
        [ -n "$n" ] || continue
        if [ $# -gt 0 ]; then
            case " $* " in *" $n "*) ;; *) continue ;; esac
        fi
        # On LEON3 the trap of a debug stop halts by itself, with no debugger:
        # the trap table sends it to error mode, and RTEMS does not see it
        leon3_debug=
        case $PLATFORM$n in rtems5*10) leon3_debug=1 ;; esac
        [ "$CPUS" -gt 1 ] || core1=any
        {
            [ "$n" = 9 ] || echo "PASS 50"
            if [ -z "$leon3_debug" ]; then
                echo "LOG 920 $source"
                [ "$code" = "-" ] || echo "LOG 921 $code"
                [ "$passes" = "-" ] || echo "LOG 922 $passes"
            fi
            case $handler in
                yes) echo "PASS 52"; echo "DONE 9" ;;
                once) echo "PASS 52" ;;
            esac
        } > "$TEST_DIR/$EXPECTED"
        TEST_CFLAGS="-DTEST_FATAL_CASE=$n"
        [ "$n" != 10 ] || TEST_CFLAGS="$TEST_CFLAGS -DTERMINA__PROFILE__DEBUG"
        export TEST_CFLAGS
        bad=0
        if ! "$TEST_DIR/../common/run_test.sh" > "$TEST_DIR/case.tmp" 2>&1; then
            grep -E 'missing|FAIL' "$TEST_DIR/case.tmp"
            bad=1
        fi
        if [ -n "$leon3_debug" ]; then
            grep -q 'CPU 0 in error mode: tt=0x80' "$TEST_DIR/run-$PLATFORM-${CPUS}cpu.log" \
                || fail "no stop in the debug trap"
        else
            check_end
        fi
        if [ "$handler" = no ] && tr -d '\r' < "$TEST_DIR/run-$PLATFORM-${CPUS}cpu.log" | grep -q '^LOG 900'; then
            fail "the handler ran"
        fi
        cp "$TEST_DIR/run-$PLATFORM-${CPUS}cpu.log" "$TEST_DIR/run-$PLATFORM-$name.log"
        if [ "$bad" -eq 0 ]; then
            echo "[smp_fatal $PLATFORM case $name] PASSED"
        else
            failed=1
        fi
    done <<EOF
$CASES
EOF
done
rm -f "${TEST_DIR:?}/${EXPECTED:?}" "${TEST_DIR:?}/case.tmp"
exit $failed
