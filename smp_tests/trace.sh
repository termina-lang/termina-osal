#!/bin/sh
# ./trace.sh <leon3|zynq|board> <case|all>
#
# Follows how each core ends the system in a case of smp_fatal: the case is
# built, a breakpoint is set on each function of the path and every hit is
# written down in order, with its core. Breakpoints are set only once the
# failure is close, because the cores interrupt each other all the time.
#
#   leon3    TSIM
#   zynq     QEMU and GDB
#   board    the Nexys A7 through GRMON (it runs ddr2delay scan first)
#   <case>   a number or a name of the CASES of smp_fatal/run.sh
#
# Each trace goes to smp_fatal/trace-flow-<target>-<name>.log and to the
# terminal. "c0 <function>" is a hit on core 0.
#
# TSIM, QEMU, RTEMS6_PREFIX, RCC_PREFIX, GDB_PORT (2340): the tools and the port.
set -eu

HERE=$(cd "$(dirname "$0")" && pwd)
TEST_DIR=$HERE/smp_fatal
TSIM=${TSIM:-tsim-leon3}
QEMU=${QEMU:-/opt/qemu/bin/qemu-system-arm}
RTEMS6_PREFIX=${RTEMS6_PREFIX:-/opt/rtems/6}
RCC_PREFIX=${RCC_PREFIX:-/opt/rcc}
GDB_PORT=${GDB_PORT:-2340}

# The path of an exception, on every target
FUNCTIONS="termina__except__division_by_zero termina__except__arithmetic_overflow
           termina__except__processor_fault termina__except__kernel_failure
           termina__except__stack_overflow termina__rtems__except__stack_overflow
           termina__rtems__platform__processor_fault termina__shared__except__raise
           termina__os__exec__quiesce _SMP_Request_shutdown
           CFault__on_fault _Terminate
           termina__rtems__except__fatal_extension bsp_fatal_extension
           termina__rtems__exec__park bsp_inter_processor_interrupt"
# Only the first trap handler, by target. No breakpoint on the loops where a
# core ends: leon3_power_down_loop would stop GRMON for ever, and GDB hangs
# stepping over the wfi of _CPU_Thread_Idle_body
FUNCTIONS_LEON3="$FUNCTIONS termina__exec__reboot bsp_spurious_handler _CPU_Fatal_halt"
FUNCTIONS_ZYNQ="$FUNCTIONS _ARMV4_Exception_undef_default _ARM_Exception_default"

usage() {
    sed -n '2,16s/^# \{0,1\}//p' "$0"
    exit 2
}

# Keeps a line only if it differs from the one before: a repeated stop is noise
squeeze() {
    awk '$0 != last { print } { last = $0 }'
}

# Writes the function of the address in "core 1 ended at <address>"
symbol_of_end() {
    while IFS= read -r line; do
        case $line in
            "core 1 ended at "*)
                pc=${line##*0x}
                "$RCC_PREFIX/bin/sparc-gaisler-rtems5-nm" -n "$1" | awk -v pc="$pc" '
                    ($1 "") > (pc "") { exit }
                    { name = $3 }
                    END { print "core 1 ended in " name }'
                ;;
            *)
                printf '%s\n' "$line"
                ;;
        esac
    done
}

# trace_leon3 <binary> <first function>
trace_leon3() {
    cmds=$TEST_DIR/trace.cmds
    {
        echo "load $1"
        echo "bp $2"
        echo "run 0x40000000 5 s"
        echo "puts ARMED"
        for f in $FUNCTIONS_LEON3; do
            echo "catch {bp $f}"
        done
        # TSIM has no way to tell the script that the program ended: the
        # repeated stops are removed below
        echo 'for {set i 0} {$i < 60} {incr i} { cont 3 s }'
        echo "puts OVER"
        echo "cpu 1"
        echo "bt"
        echo "mem _Internal_errors_What_happened 8"
        echo "quit"
    } > "$cmds"
    $TSIM -numcpus 2 -c "$cmds" 2>&1 | tr -d '\r' | sed -n '/^ *ARMED/,$p' \
        | grep -E 'stopped at breakpoint|exited|in error mode|Unexpected trap|^(DONE|LOG 9)|^ *OVER|^ *#0 |^ *0x[0-9a-f]+ +[0-9a-f]{8} +[0-9a-f]{8} ' \
        | sed -E -e 's/^ *CPU ([0-9]) stopped at breakpoint [0-9]+: ([^ ]+).*/c\1 \2/' \
                 -e 's/^ *OVER$/-- end/' \
                 -e 's/^ *#0 +0x[0-9a-f]+ +0x[0-9a-f]+ +([^ ]+).*/core 1 ended in \1/' \
                 -e 's/^ +//' \
                 -e 's/^ *0x[0-9a-f]+ +([0-9a-f]{8}) +([0-9a-f]{8}) .*/What_happened source=0x\1 code=0x\2/' \
        | squeeze
    rm -f "${cmds:?}"
}

# trace_zynq <binary> <first function>
trace_zynq() {
    script=$TEST_DIR/trace.gdb
    uart=$TEST_DIR/trace.uart
    known=$("$RTEMS6_PREFIX/bin/arm-rtems6-nm" "$1")
    {
        echo "set pagination off"
        echo "set confirm off"
        echo "target remote :$GDB_PORT"
        echo "break $2"
        echo "continue"
        printf '%s\n' 'echo ARMED\n'
        for f in $FUNCTIONS_ZYNQ; do
            if printf '%s\n' "$known" | grep -qE " [tT] $f\$"; then
                echo "break $f"
                echo "commands"
                echo "silent"
                printf '%s\n' "printf \"c%d $f\\n\", \$_thread-1"
                echo "continue"
                echo "end"
            fi
        done
        # The last stop, with no commands: the core that resets the system,
        # Termina (reboot) or RTEMS (an exit)
        for f in termina__exec__reboot bsp_reset; do
            echo "break $f"
            echo "commands"
            echo "silent"
            printf '%s\n' "printf \"c%d $f\\n\", \$_thread-1"
            echo "end"
        done
        echo "delete 1"
        echo "continue"
        printf '%s\n' 'echo -- end\n'
        echo "info threads"
        echo "kill"
        echo "quit"
    } > "$script"
    timeout 40 "$QEMU" -M xilinx-zynq-a9 -m 256M -smp 2 -display none -monitor none \
        -no-reboot -net none -serial null -serial "file:$uart" -kernel "$1" \
        -S -gdb "tcp::$GDB_PORT" > /dev/null 2>&1 &
    qemu=$!
    sleep 1
    timeout 38 "$RTEMS6_PREFIX/bin/arm-rtems6-gdb" -q -batch -x "$script" "$1" 2>&1 \
        | sed -n '/^ARMED/,$p' \
        | grep -E '^c[01] |^-- end|Thread 1\.[12] |exited' \
        | sed -E 's/^[* ]+[12] +Thread 1\.[12] \(CPU#([01]) \[([a-z]+) *\]\) ([^ ]+).*/core \1 ended \2 in \3/' \
        | squeeze
    wait "$qemu" || true
    tr -d '\r' < "$uart" | grep -E '^(fatal|exit) (source|code)|^\*\*\*|^DONE|^LOG 900' || true
    rm -f "${script:?}" "${uart:?}"
}

# trace_board <binary> <first function>
trace_board() {
    cmds=$TEST_DIR/trace.tcl
    reboot=$("$RCC_PREFIX/bin/sparc-gaisler-rtems5-nm" "$1" \
             | awk '$3 == "termina__exec__reboot" { print "0x" $1 }')
    {
        # The scan can settle on the edge of the working window, and the
        # memory then reads 0: starting from the default delays avoids it
        echo "ddr2delay reset"
        echo "ddr2delay scan"
        echo "load $1"
        echo "bp $2"
        echo "run"
        echo "puts ARMED"
        for f in $FUNCTIONS_LEON3; do
            echo "catch {bp $f}"
        done
        # cont gives a signal per core. SIGTERM is the end of the program (an
        # exit), and any other signal twice in a row is a core that stays
        # halted. Termina ends in termina__exec__reboot: after it the core is
        # in error mode, which -nb does not report, and cont would never
        # return, so the trace stops there. The debug stop is the first
        # instruction of the reboot, a ta 1, which GRMON takes for its own
        # breakpoint there. -nb keeps the breakpoints
        echo 'set last {}'
        echo 'for {set i 0} {$i < 60} {incr i} {'
        echo '    set stop [cont]'
        echo '    if {[lsearch $stop SIGTERM] >= 0} { break }'
        echo '    if {$stop eq $last && [lsearch -not $stop SIGTRAP] >= 0} { break }'
        echo '    set last $stop'
        echo '    set ended 0'
        echo '    foreach c {0 1} {'
        echo '        cpu active $c'
        echo "        if {[reg pc] == $reboot} { set ended 1 }"
        echo '    }'
        echo '    cpu active 0'
        echo '    if {$ended} { break }'
        echo '}'
        echo "puts OVER"
        echo "cpu active 1"
        echo "bt"
        echo "mem _Internal_errors_What_happened 8"
        echo "quit"
    } > "$cmds"
    timeout -s KILL 120 grmon -digilent -u -nb -c "$cmds" 2>&1 | tr -d '\r' \
        | sed -n '/^ *ARMED/,$p' \
        | awk '
            /CPU [01]: +Breakpoint [0-9]+ hit/ { core = $2; sub(":", "", core); next_is_stop = 1; next }
            next_is_stop {
                next_is_stop = 0
                if (match($0, /<[A-Za-z_0-9]+/)) {
                    print "c" core " " substr($0, RSTART + 1, RLENGTH - 1)
                }
                next
            }
            /CPU [01]: +(Program exited|Unknown breakpoint|Error mode)/ { sub(/^ +/, ""); print; next }
            /^ *(DONE|LOG 9|Unexpected trap)/ { sub(/^ +/, ""); print; next }
            /^ *OVER$/ { print "-- end"; next }
            /^ *#0 / { print "core 1 ended at " $2; next }
            /^ *0x[0-9a-f]+ +[0-9a-f]{8} +[0-9a-f]{8} / { print "What_happened source=0x" $2 " code=0x" $3; next }' \
        | squeeze | symbol_of_end "$1"
    rm -f "${cmds:?}"
}

# trace_case <target> <number> <name>
trace_case() {
    case $1 in
        leon3) platform=rtems5-leon3sfmp-nexysa7_2c ;;
        board) platform=rtems5-leon3sfmp-nexysa7_2c ;;
        zynq)  platform=rtems6-zynq7000-pynqz2_2c ;;
        *)     usage ;;
    esac
    "$TEST_DIR/run.sh" "$platform" "$2" > /dev/null 2>&1 || true
    bin=$TEST_DIR/.work/build/$platform/bin/smp_fatal
    first=test_fatal_raise
    # Case 9 fails before any task runs
    [ "$2" != 9 ] || first=termina__app__init
    log=$TEST_DIR/trace-flow-$1-$3.log
    {
        echo "# smp_fatal case $2 ($3) on $1"
        "trace_$1" "$bin" "$first"
    } > "$log"
    cat "$log"
}

[ $# -eq 2 ] || usage

# The cases: the table of smp_fatal/run.sh
cases=$(sed -n "/^CASES='/,/^'/p" "$TEST_DIR/run.sh" | awk 'NF > 1 { print $1, $2 }')
found=
while read -r number name; do
    if [ "$2" = all ] || [ "$2" = "$number" ] || [ "$2" = "$name" ]; then
        found=1
        trace_case "$1" "$number" "$name"
    fi
done <<EOF
$cases
EOF
[ -n "$found" ] || usage
