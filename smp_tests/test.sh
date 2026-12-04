#!/bin/bash
# ./test.sh [options] [<test>...]
#
# Runs SMP tests. Without <test> it is a menu: it lists the tests with a
# number and the current settings, and asks which tests to run (one number,
# several: 1 4 7, a range: 2-5, or a for all); s changes the settings, and
# after each run it comes back to the menu. With <test> (a name or a number)
# it runs them once and exits.
#
#   -nx7    only the LEON3 build (rtems5-leon3sf-nexysa7 or
#           rtems5-leon3sfmp-nexysa7_<n>c: the one of the test's cores)
#   -pyn    only the Zynq build (rtems6-zynq7000-pynqz2_2c)
#   -b      LEON3 on the Nexys A7 through GRMON instead of TSIM. Before each
#           test it loads the bitstream of the test's platform if the board
#           has another one (see BOARD_DESIGNS in local.conf.example)
#   -p      print what each line of the output means, plus notes of key
#           moments (PRINT=1)
#   -t      trace of the OSAL paths (run.sh -debug)
#   -d      debug: build one test and stop it, loaded, in the TSIM console,
#           at the GRMON prompt (-b) or in QEMU waiting for GDB, to set
#           breakpoints and run it by hand; nothing is checked
#   -g      with -d: wait for GDB (TSIM or GRMON) instead of the console
#   -O0     build with -O0 -g3, easier to step
#   -m      mute: the test helpers print nothing and take no lock, so that
#           stepping meets no printing code (turns -p and -t off; a run is
#           not checked)
#   -s <s>  run time in seconds (default: the test's own)
#   -r      reprogram the board over JTAG first (a hard reset; local.conf),
#           also when it already has the right bitstream
#   -R      on a board error, reprogram the board and run the test again
#   -a      all the tests, no question
#   -l      list the tests and exit
#   -h      this help
#
# In the menu, the same settings are letters, typed in any order after s
# (s bpd = -b -p -d): see the settings line of the menu.
set -u
HERE=$(cd "$(dirname "$0")" && pwd)
# The platform keys of -nx7 and -pyn: a test has one platform of each
NX7=nx7
PYN=pyn

usage() {
    sed -n '2,36s/^# \{0,1\}//p' "$0"
    exit "${1:-2}"
}

ONLY= BOARD= PRINT= TRACE= MUTE= DEBUG= GDB= PROFILE= TEST_SECONDS= REPROG= RETRY= ALL= LIST=
while [ $# -gt 0 ]; do
    case $1 in
        -nx7) ONLY=$NX7 ;;
        -pyn) ONLY=$PYN ;;
        -b) BOARD=1 ;;
        -p) PRINT=1 ;;
        -t) TRACE=1 ;;
        -d) DEBUG=1 ;;
        -g) GDB=1 ;;
        -O0) PROFILE=debug ;;
        -m) MUTE=1 ;;
        -s) shift; TEST_SECONDS=${1:-}; [[ $TEST_SECONDS =~ ^[0-9]+$ ]] || usage ;;
        -r) REPROG=1 ;;
        -R) RETRY=1 ;;
        -a) ALL=1 ;;
        -l) LIST=1 ;;
        -h) usage 0 ;;
        -*) echo "unknown option $1"; usage ;;
        *) break ;;
    esac
    shift
done

# ---------------------------------------------------------------- the tests

# In byte order, so that each test comes before its _4cores variant
mapfile -t TESTS < <(for r in "$HERE"/*/run.sh; do basename "$(dirname "$r")"; done | LC_ALL=C sort)

# Platforms a test is built for, from its run.sh
platforms_of() {
    local f=$HERE/$1/run.sh
    if grep -q '^PLATFORMS=' "$f"; then
        sed -n 's/^PLATFORMS="\(.*\)"/\1/p' "$f"
    else
        sed -n 's/^PLATFORM=\(.*\)/\1/p' "$f"
    fi
}

# What a test checks, from the Feature column of README.md
feature_of() {
    sed -n "s/^| \`$1\` | \([^|]*\) |.*/\1/p" "$HERE/README.md" | head -1
}

# Short name of a platform: nx7 or pyn, plus the _<n>c of its name if it has
# one (nx7, nx7_2c, nx7_4c, pyn_2c)
short() {
    case $1 in
        *-nexysa7_*c) printf 'nx7_%s' "${1##*_}" ;;
        *-nexysa7) printf 'nx7' ;;
        *-pynqz2_*c) printf 'pyn_%s' "${1##*_}" ;;
        *-pynqz2) printf 'pyn' ;;
        "$NX7"|"$PYN") printf '%s' "$1" ;;
        *) printf '%s' "$1" ;;
    esac
}

# The platform of test $1 that key $2 (nx7, pyn) selects, empty when none
platform_of() {
    local q
    for q in $(platforms_of "$1"); do
        case $2:$q in
            nx7:*-nexysa7|nx7:*-nexysa7_*|pyn:*-pynqz2|pyn:*-pynqz2_*) printf '%s' "$q"; return 0 ;;
        esac
    done
    return 1
}

list_tests() {
    local i=1 t p tags
    for t in "${TESTS[@]}"; do
        tags=
        for p in $(platforms_of "$t"); do
            tags="$tags$(short "$p") "
        done
        case $t in *_4cores) tags="${tags}(board)" ;; esac
        printf '%3d) %-22s %-16s %s\n' "$i" "$t" "$tags" "$(feature_of "$t")"
        i=$((i + 1))
    done
}

# Turns numbers, ranges, names or "a" into test names (in $SELECTED)
SELECTED=()
select_tests() {
    local w n a b
    SELECTED=()
    for w in "$@"; do
        if [ "$w" = a ]; then
            SELECTED=("${TESTS[@]}")
            return 0
        elif [[ $w =~ ^([0-9]+)-([0-9]+)$ ]]; then
            a=${BASH_REMATCH[1]}
            b=${BASH_REMATCH[2]}
            for ((n = a; n <= b; n++)); do
                [ "$n" -ge 1 ] && [ "$n" -le ${#TESTS[@]} ] || { echo "no test number $n"; return 1; }
                SELECTED+=("${TESTS[$((n - 1))]}")
            done
        elif [[ $w =~ ^[0-9]+$ ]]; then
            [ "$w" -ge 1 ] && [ "$w" -le ${#TESTS[@]} ] || { echo "no test number $w"; return 1; }
            SELECTED+=("${TESTS[$((w - 1))]}")
        elif [ -f "$HERE/${w%/}/run.sh" ]; then
            SELECTED+=("${w%/}")
        else
            echo "no test $w"
            return 1
        fi
    done
    [ ${#SELECTED[@]} -gt 0 ]
}

# ---------------------------------------------------------------- settings

# One letter per setting, for the menu: s bpd = -b -p -d
on() { [ -n "$1" ] && printf '\033[1mON\033[0m' || printf 'off'; }

show_settings() {
    local plat=both secs="test's"
    [ -n "$ONLY" ] && plat=$(short "$ONLY")
    [ -n "$TEST_SECONDS" ] && secs="${TEST_SECONDS}s"
    echo "Settings:  b board $(on "$BOARD")   p print $(on "$PRINT")   t trace $(on "$TRACE")   d debug $(on "$DEBUG")   g gdb $(on "$GDB")   o -O0 $(on "$PROFILE")   m mute $(on "$MUTE")"
    echo "           n/y platform: $plat (n = nx7, y = pyn, again = both)   s<sec> run time: $secs"
    echo "           r reprogram before the next run $(on "$REPROG")   e reprogram and retry on a board error $(on "$RETRY")   c all off"
}

# Applies setting letters: "bpd" toggles b, p and d; "s20" sets 20 s, "s0"
# goes back to the test's own run time; "c" clears everything
toggle() { if [ -n "$1" ]; then printf ''; else printf 1; fi; }

apply_settings() {
    local w=$* c i n
    w=${w// /}
    i=0
    while [ $i -lt ${#w} ]; do
        c=${w:$i:1}
        i=$((i + 1))
        case $c in
            b) BOARD=$(toggle "$BOARD") ;;
            p) PRINT=$(toggle "$PRINT") ;;
            t) TRACE=$(toggle "$TRACE") ;;
            d) DEBUG=$(toggle "$DEBUG") ;;
            g) GDB=$(toggle "$GDB") ;;
            m) MUTE=$(toggle "$MUTE") ;;
            o) if [ -n "$PROFILE" ]; then PROFILE=; else PROFILE=debug; fi ;;
            n) if [ "$ONLY" = "$NX7" ]; then ONLY=; else ONLY=$NX7; fi ;;
            y) if [ "$ONLY" = "$PYN" ]; then ONLY=; else ONLY=$PYN; fi ;;
            r) REPROG=$(toggle "$REPROG") ;;
            e) RETRY=$(toggle "$RETRY") ;;
            c) BOARD= PRINT= TRACE= MUTE= DEBUG= GDB= PROFILE= ONLY= TEST_SECONDS= REPROG= RETRY= ;;
            s)
                n=
                while [ $i -lt ${#w} ] && [[ ${w:$i:1} =~ [0-9] ]]; do
                    n="$n${w:$i:1}"
                    i=$((i + 1))
                done
                if [ -z "$n" ] || [ "$n" -eq 0 ]; then TEST_SECONDS=; else TEST_SECONDS=$n; fi
                ;;
            -) ;;
            *) echo "no setting '$c'" ;;
        esac
    done
}

# ---------------------------------------------------------------- the board

# The design (bitstream) a Nexys A7 platform needs: its name without the OS
# (rtems5-leon3sfmp-nexysa7_2c -> leon3sfmp-nexysa7_2c), or the design that
# BOARD_DESIGNS of local.conf gives it ("<bitstream>=<design> ...")
design_of() {
    local bit=${1#*-} pair designs
    designs=$( [ -f "$HERE/local.conf" ] && . "$HERE/local.conf" && printf '%s' "${BOARD_DESIGNS:-}")
    for pair in $designs; do
        [ "${pair%%=*}" = "$bit" ] && { printf '%s' "${pair#*=}"; return 0; }
    done
    printf '%s' "$bit"
}

# The design the board has, as the last reprogram from here left it (empty:
# unknown, for instance after a power cycle)
BOARD_STATE=$HERE/.board_design
loaded_design() {
    [ -f "$BOARD_STATE" ] && cat "$BOARD_STATE"
    return 0
}

# Before a board run of test $1: loads the design of its Nexys A7 platform
# when the board has another one or an unknown one
ensure_design() {
    local p design
    [ -n "$BOARD" ] || return 0
    p=$(platform_of "$1" "$NX7") || return 0
    design=$(design_of "$p")
    [ "$(loaded_design)" = "$design" ] && return 0
    reprogram "$design"
}

# Programs design $1 into the FPGA over JTAG (a hard reset)
reprogram() {
    local conf=$HERE/local.conf design=$1
    if [ ! -f "$conf" ]; then
        echo "reprogramming needs $conf with BOARD_PROG_DIR and VIVADO_SETTINGS (see local.conf.example)"
        return 1
    fi
    # shellcheck source=/dev/null
    . "$conf"
    rm -f "$BOARD_STATE"
    echo "[board] reprogramming the FPGA over JTAG with $design"
    (cd "$BOARD_PROG_DIR" && VIVADO_SETTINGS=$VIVADO_SETTINGS \
        bash ./prog.sh -c JTAG -p "$design" < /dev/null > "$HERE/reprogram.log" 2>&1) \
        || { echo "[board] prog.sh failed (log: $HERE/reprogram.log)"; return 1; }
    grep -q 'End of startup status: HIGH' "$HERE/reprogram.log" \
        || { echo "[board] the FPGA did not start (log: $HERE/reprogram.log)"; return 1; }
    # Vivado's hardware server keeps the cable for a moment after it exits
    sleep 5
    printf '%s\n' "$design" > "$BOARD_STATE"
    echo "[board] reprogrammed"
}

# ---------------------------------------------------------------- debug

debug_test() {
    local t=$1 n TEST_DIR PLATFORM CPUS TEST_CFLAGS TEST_LDFLAGS trace=$TRACE
    TEST_DIR=$HERE/$t
    if [ -n "$ONLY" ]; then
        PLATFORM=$(platform_of "$t" "$ONLY") || { echo "$t has no $ONLY build"; return 1; }
    else
        PLATFORM=$(platforms_of "$t" | awk '{print $1}')
    fi
    # The processors of the test's run.sh, or else the cores of the platform
    CPUS=$(sed -n 's/^CPUS=\${CPUS:-\([0-9]*\)}$/\1/p; s/^CPUS=\([0-9]*\)$/\1/p' "$TEST_DIR/run.sh" | head -1)
    [ -n "$CPUS" ] || CPUS=$(sed -n 's/^#define CORES_NUM \([0-9]*\)U.*/\1/p' \
        "$HERE/../platform/$PLATFORM/include/platform.h")
    ensure_design "$t" || return 1
    # The same build as its run.sh
    TEST_CFLAGS=$(sed -n 's/^TEST_CFLAGS="\(.*\)"/\1/p' "$TEST_DIR/run.sh")
    TEST_LDFLAGS=$(sed -n 's/^TEST_LDFLAGS="\(.*\)"/\1/p' "$TEST_DIR/run.sh")
    if [ "$t" = smp_fatal ]; then
        # One build per way of ending: which one
        echo "smp_fatal cases:"
        sed -n "/^CASES='/,/^'/p" "$TEST_DIR/run.sh" | awk 'NF >= 2 && $1 ~ /^[0-9]+$/ { printf "%3d) %s\n", $1, $2 }'
        read -r -p 'Case: ' n
        [[ $n =~ ^[0-9]+$ ]] || return 1
        TEST_CFLAGS="-DTEST_FATAL_CASE=$n"
        [ "$n" != 10 ] || TEST_CFLAGS="$TEST_CFLAGS -DTERMINA__PROFILE__DEBUG"
        trace=1
    fi
    TEST_DIR=$TEST_DIR PLATFORM=$PLATFORM CPUS=$CPUS SECONDS=0 CONSOLE=1 TRACE=$trace \
        GDB=$GDB TEST_CFLAGS=$TEST_CFLAGS TEST_LDFLAGS=$TEST_LDFLAGS \
        BOARD=$BOARD PRINT=$PRINT MUTE=$MUTE PROFILE=$PROFILE "$HERE/common/run_test.sh"
}

# ---------------------------------------------------------------- run

RESULTS=()
run_one() {
    # $1 test, $2 platform or empty (the test's own)
    local t=$1 p=${2:-} out status label q
    if [ -n "$p" ]; then
        label=$(short "$p")
    else
        label=
        for q in $(platforms_of "$t"); do
            label="$label$(short "$q") "
        done
    fi
    out=$(mktemp)
    if ! ensure_design "$t"; then
        RESULTS+=("FAILED   $t $label (the board could not be reprogrammed)")
        rm -f "$out"
        return
    fi
    BOARD=$BOARD PRINT=$PRINT MUTE=$MUTE PROFILE=$PROFILE TEST_SECONDS=$TEST_SECONDS \
        "$HERE/$t/run.sh" ${TRACE:+-debug} ${p:+"$p"} 2>&1 | tee "$out"
    status=${PIPESTATUS[0]}
    if [ -n "$RETRY" ] && grep -q '\[board error\]' "$out"; then
        reprogram "$(design_of "$(platform_of "$t" "$NX7")")" && {
            BOARD=$BOARD PRINT=$PRINT MUTE=$MUTE PROFILE=$PROFILE TEST_SECONDS=$TEST_SECONDS \
                "$HERE/$t/run.sh" ${TRACE:+-debug} ${p:+"$p"} 2>&1 | tee "$out"
            status=${PIPESTATUS[0]}
        }
    fi
    if grep -q 'RAN muted' "$out" && [ "$status" -eq 0 ]; then
        RESULTS+=("RAN      $t $label (muted, not checked)")
    elif grep -q 'SKIPPED' "$out" && ! grep -qE 'PASSED|FAILED' "$out"; then
        RESULTS+=("SKIPPED  $t $label")
    elif [ "$status" -eq 0 ]; then
        RESULTS+=("PASSED   $t $label")
    else
        RESULTS+=("FAILED   $t $label")
    fi
    rm -f "$out"
}

# Runs (or debugs) $SELECTED with the current settings; false if one failed
run_selected() {
    local t p
    if [ -n "$REPROG" ]; then
        # The design of the first test (the next ones load theirs if needed)
        reprogram "$(design_of "$(platform_of "${SELECTED[0]}" "$NX7")")" || return 1
        # Once: a hard reset before this run only
        REPROG=
    fi
    if [ -n "$DEBUG" ]; then
        [ ${#SELECTED[@]} -eq 1 ] || { echo "debug takes one test"; return 1; }
        debug_test "${SELECTED[0]}"
        return
    fi
    RESULTS=()
    for t in "${SELECTED[@]}"; do
        echo "################ $t"
        if [ -n "$ONLY" ]; then
            if p=$(platform_of "$t" "$ONLY"); then
                run_one "$t" "$p"
            else
                echo "[$t] no $ONLY build"
                RESULTS+=("SKIPPED  $t (no $(short "$ONLY") build)")
            fi
        else
            run_one "$t" ""
        fi
    done
    echo
    echo "################ summary"
    printf '%s\n' "${RESULTS[@]}"
    ! printf '%s\n' "${RESULTS[@]}" | grep -q '^FAILED'
}

# ---------------------------------------------------------------- main

if [ -n "$LIST" ]; then
    list_tests
    exit 0
fi

# Tests on the command line: run them once
if [ -n "$ALL" ] || [ $# -gt 0 ]; then
    if [ -n "$ALL" ]; then
        SELECTED=("${TESTS[@]}")
    else
        select_tests "$@" || exit 2
    fi
    run_selected
    exit $?
fi

# The menu, until q
while true; do
    echo
    list_tests
    echo
    show_settings
    echo
    read -r -p 'Tests (3 | 1 4 7 | 2-5 | a = all), s <letters> = settings, q = quit: ' answer || exit 0
    case $answer in
        q|quit|exit) exit 0 ;;
        '') ;;
        s[0-9]*)
            apply_settings "$answer"
            ;;
        s|s\ *)
            letters=${answer#s}
            if [ -z "${letters// /}" ]; then
                show_settings
                read -r -p 'Settings (letters in any order, e.g. bpd): ' letters || exit 0
            fi
            apply_settings "$letters"
            ;;
        *)
            # shellcheck disable=SC2086
            select_tests $answer && run_selected
            ;;
    esac
done
