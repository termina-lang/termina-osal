#!/bin/sh
# Applies the patches of a test (smp_patch/patch.sh), builds the result
# (smp_patch/build) against this OSAL, runs it and checks its output. Called by
# the run.sh of each test, which sets:
#
#   TEST_DIR   folder of the test
#   PLATFORM   OSAL platform to build for (e.g. rtems5-leon3sf-nexysa7)
#   CPUS       processors simulated by TSIM
#   SECONDS    simulated (or, on posix-gcc, real) run time
#
# The test passes when the output has no FAIL line and contains every line of
# TEST_DIR/expected.txt. Build and run logs go to TEST_DIR/build.log and
# TEST_DIR/run.log. TSIM is tsim-leon3 unless the TSIM variable says otherwise.

set -eu

OSAL_DIR=$(cd "$(dirname "$0")/../.." && pwd)
TSIM=${TSIM:-tsim-leon3}

name=$(basename "$TEST_DIR")
app=$TEST_DIR/smp_patch/build

echo "[$name] applying the patches"
"$TEST_DIR/smp_patch/patch.sh" > /dev/null

echo "[$name] building smp_patch/build for $PLATFORM"
if ! make -s -C "$app" PLATFORM="$PLATFORM" TERMINA_OSAL_DIR="$OSAL_DIR" \
        > "$TEST_DIR/build.log" 2>&1; then
    tail -30 "$TEST_DIR/build.log"
    echo "[$name] BUILD FAILED (log: $TEST_DIR/build.log)"
    exit 1
fi

# The generated Makefile names the binary after the project
bin=$app/bin/$(sed -n 's/^PROJECT_NAME:=//p' "$app/Makefile")

case $PLATFORM in
    rtems*)
        echo "[$name] running on TSIM, $CPUS processor(s), $SECONDS s"
        cmds=$TEST_DIR/tsim.cmds
        printf 'load %s\nrun 0x40000000 %s s\nquit\n' "$bin" "$SECONDS" > "$cmds"
        "$TSIM" -numcpus "$CPUS" -c "$cmds" > "$TEST_DIR/run.log" 2>&1 || true
        rm -f "$cmds"
        ;;
    *)
        echo "[$name] running natively for $SECONDS s"
        timeout "$SECONDS" "$bin" > "$TEST_DIR/run.log" 2>&1 || true
        ;;
esac

# Lines of the test protocol only, without the carriage returns of the console
result=$(tr -d '\r' < "$TEST_DIR/run.log" | grep -E '^(PASS|FAIL|LOG|DONE) ' || true)

ok=1
if printf '%s\n' "$result" | grep -q '^FAIL '; then
    printf '%s\n' "$result" | grep '^FAIL ' | sort | uniq -c | head -10
    ok=0
fi
while IFS= read -r line; do
    case $line in ''|'#'*) continue ;; esac
    if ! printf '%s\n' "$result" | grep -qxF "$line"; then
        echo "[$name] missing: $line"
        ok=0
    fi
done < "$TEST_DIR/expected.txt"

if [ $ok -eq 1 ]; then
    echo "[$name] PASSED"
else
    echo "[$name] FAILED (log: $TEST_DIR/run.log)"
    exit 1
fi
