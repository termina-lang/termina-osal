#!/bin/sh
# ./run.sh [-debug] [<platform> [<case>...]]  Builds smp_fatal once per case,
# always with the trace (so -debug changes nothing), and checks how the system
# ends. Without a platform: every platform below. CPUS=1 for a
# single-core copy of the test.
#
# What is checked in each case:
#   - the handler ran as the case expects, never twice (PASS 52);
#   - the fatal extension got the expected source and code (LOG 920, 921) and
#     the expected number of passes (LOG 922), or was never entered;
#   - how the system ended. Termina ends it: on LEON3 the core that failed is in
#     error mode in termina__exec__reboot, the other core in
#     termina__rtems__exec__park, and What_happened is empty; on Zynq the reset
#     stops QEMU and the BSP prints no fatal cause. An exit ends through RTEMS.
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

RCC_PREFIX=${RCC_PREFIX:-/opt/rcc}

# source, code, passes: what the fatal extension must get, - for "not exact",
# none when it is never entered. end: termina when Termina ends the system,
# rtems when RTEMS does (exit). With two failures (7, 8) the core that fails
# second parks too, and passes cannot tell.
# case name       source code passes handler  end
CASES='
1  termina        none   -    -      yes      termina
2  trap           9      -    1      yes      termina
3  kernel         0      5    1      yes      termina
4  stack          none   -    -      yes      termina
5  handler_fault  9      -    1      once     termina
6  no_handler     none   -    -      no       termina
7  both_termina   none   -    -      yes      termina
8  both_kernel    0      -    -      yes      termina
9  init_failure   none   -    -      no       termina
10 debug_stop     none   -    -      yes      debug
11 exit           5      3    1      no       rtems
'

failed=0

fail() {
    echo "[smp_fatal $PLATFORM case $name] $1"
    bad=1
}

# Function of a LEON3 address of the binary of the case
function_at() {
    "$RCC_PREFIX/bin/sparc-gaisler-rtems5-nm" -n "$bin" | awk -v pc="$1" '
        ($1 "") > (pc "") { exit }
        $2 ~ /^[tT]$/ { name = $3 }
        END { print name }'
}

# End of the case, from the run log
check_end() {
    log=$TEST_DIR/run-$PLATFORM-${CPUS}cpu.log
    bin=$TEST_DIR/smp_patch/build/$PLATFORM/bin/smp_fatal
    case $PLATFORM$end in
        rtems5*termina)
            grep -qE 'error mode: tt=0x80, trap instruction' "$log" \
                || fail "no core in error mode"
            line=$(grep -E '^ *0x[0-9a-f]+ +[0-9a-f]{8} +[0-9a-f]{8}' "$log" | tail -1)
            set -- $line
            [ "$2$3" = 0000000000000000 ] || fail "RTEMS ended it: What_happened $2 $3"
            # Where each core stopped: one in the reboot, the others parked
            ended=$(grep -E '^ +pc: +[0-9a-f]{8}' "$log" | head -"$CPUS" | awk '{ print $2 }' \
                    | while read -r pc; do function_at "$pc"; done | sort | tr '\n' ' ')
            want="termina__exec__reboot "
            [ "$CPUS" -lt 2 ] || want="termina__exec__reboot termina__rtems__exec__park "
            [ "$ended" = "$want" ] || fail "the cores ended in: $ended"
            ;;
        rtems6*termina)
            tr -d '\r' < "$log" | grep -qx 'QEMU status 0' || fail "no reset"
            tr -d '\r' < "$log" | grep -qE '^(fatal|exit) source' && fail "RTEMS ended it"
            # One core runs alone to the end (a fault in the handler quiesces
            # it twice); the other one is shut down by its quiesce, or loses
            # the quiesce to it (7, 8) and parks there
            alone=$(grep -oE 'c[0-9] quiesce this core runs alone' "$log" | sort -u | wc -l)
            [ "$alone" -eq 1 ] || fail "$alone cores ran the end"
            if [ "$CPUS" -gt 1 ]; then
                grep -qE 'park shut down by the quiesce|c[0-9] quiesce enter' "$log" \
                    && [ "$(grep -cE 'c[0-9] (park|quiesce enter)' "$log")" -ge 2 ] \
                    || fail "no core parked"
            fi
            ;;
        rtems5*rtems)
            grep -q 'IU in error mode' "$log" || fail "core 0 is not in error mode"
            line=$(grep -E '^ *0x[0-9a-f]+ +[0-9a-f]{8} +[0-9a-f]{8}' "$log" | tail -1)
            set -- $line
            [ "$2" = "$(printf '%08x' "$source")" ] || fail "What_happened source: $2"
            [ "$3" = "$(printf '%08x' "$code")" ] || fail "What_happened code: $3"
            ;;
        rtems6*rtems)
            tr -d '\r' < "$log" | grep -qE "^exit source: $source " || fail "no exit source $source"
            tr -d '\r' < "$log" | grep -qE "^exit code: $code " || fail "no exit code $code"
            ;;
        rtems5*debug)
            # The trap of the debug stop halts by itself with no debugger: the
            # trap table sends it to error mode
            grep -q 'CPU [01] in error mode: tt=0x80' "$log" \
                && grep -q 'Before trap: *tt=0x81' "$log" \
                || fail "no stop in the debug trap"
            ;;
    esac
}

[ "${1:-}" != "-debug" ] || shift
only=${1:-$PLATFORMS}
[ $# -eq 0 ] || shift

for PLATFORM in $only; do
    export PLATFORM
    # Every check below reads what the test prints
    if [ -n "${MUTE:-}" ]; then
        echo "[smp_fatal $PLATFORM] SKIPPED: muted, nothing to check (./test.sh -d -m to step through a case)"
        continue
    fi
    # The end of each case is read from TSIM (TSIM_AFTER); on the Nexys A7 it
    # is followed with ./trace.sh board instead
    case ${BOARD:+board-}$PLATFORM in
        board-rtems5*)
            echo "[smp_fatal $PLATFORM] SKIPPED: TSIM only; on the board use ../trace.sh board all"
            continue
            ;;
    esac
    while read -r n name source code passes handler end; do
        [ -n "$n" ] || continue
        if [ $# -gt 0 ]; then
            case " $* " in *" $n "*) ;; *) continue ;; esac
        fi
        # On Zynq a debug stop with no debugger is a processor fault, which
        # reboots and stops again: it never ends (open)
        case $PLATFORM$end in
            rtems6*debug)
                echo "[smp_fatal $PLATFORM case $name] SKIPPED: loops with no debugger"
                continue
                ;;
        esac
        {
            [ "$n" = 9 ] || echo "PASS 50"
            if [ "$source" != none ]; then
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
        run_log=$TEST_DIR/run-$PLATFORM-${CPUS}cpu.log
        if [ "$source" = none ] && tr -d '\r' < "$run_log" | grep -q '^LOG 920'; then
            fail "the fatal extension was entered"
        fi
        # More passes than the case expects: the end entered it again
        if [ "$passes" != "-" ] && tr -d '\r' < "$run_log" | grep -qE "^LOG 922 $((passes + 1))\$"; then
            fail "the fatal extension was entered again"
        fi
        check_end
        if [ "$handler" = no ] && tr -d '\r' < "$run_log" | grep -q '^LOG 900'; then
            fail "the handler ran"
        fi
        cp "$run_log" "$TEST_DIR/run-$PLATFORM-$name.log"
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
