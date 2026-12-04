#!/bin/sh
# ./gen.sh <command> <test> [<platform>]
#
# The generated code of a test in the new layout:
#   <test>/termina/                  the Termina sources, new syntax
#   <test>/generated-current/<p>/    what the installed transpiler writes
#                                    (never edited by hand)
#   <test>/generated-expected/<p>/   what the transpiler should write: the
#                                    code the OSAL builds and runs (run.sh)
#
# Commands:
#   update   runs the transpiler on termina/ into generated-current, and
#            carries what it changed into generated-expected with a
#            three-way merge (git merge-file), so what generated-expected
#            adds is kept. Without generated-expected/<p> (a new test), it
#            starts as a copy of generated-current. Use it after editing termina/ or installing
#            another transpiler. A conflict leaves <<<<<<< markers in the
#            file of generated-expected and exits 1.
#   diff     generated-current (-) against generated-expected (+): what the
#            transpiler does not generate yet. -q: only the file names.
#   check    exit 0 only if both are equal: the transpiler generates what
#            is expected.
#
# Without a platform: every platform of the test (the folders of
# <test>/termina with a termina.yaml). TERMINA= picks the transpiler
# (default: termina in the PATH). The transpiler runs on a copy in
# <test>/.work (git ignored), so termina/ stays clean.
set -eu

HERE=$(cd "$(dirname "$0")" && pwd)
usage="usage: ./gen.sh update|diff [-q]|check <test> [<platform>]"

cmd=${1:-}
case $cmd in
    -h|--help|'') sed -n '2,27s/^# \{0,1\}//p' "$0"; exit 0 ;;
    update|diff|check) shift ;;
    *) echo "$usage" >&2; exit 2 ;;
esac
quiet=
if [ "${1:-}" = "-q" ]; then
    quiet=1
    shift
fi
test=${1:?$usage}
test=${test%/}
TEST_DIR=$HERE/$test
CUR=$TEST_DIR/generated-current
EXP=$TEST_DIR/generated-expected
WORK=$TEST_DIR/.work/gen
if [ ! -d "$TEST_DIR/termina" ]; then
    echo "$test has no termina/" >&2
    exit 2
fi

platforms=${2:-}
if [ -z "$platforms" ]; then
    for y in "$TEST_DIR"/termina/*/termina.yaml; do
        platforms="$platforms $(basename "$(dirname "$y")")"
    done
fi

# Files of a generated folder, relative, sorted (bin/ is a build output)
files() {
    [ -d "$1" ] || return 0
    (cd "$1" && find . -type f -not -path './bin/*' -not -name '.*' | sed 's#^\./##' | sort)
}

# Runs the transpiler for platform $1 and writes its output to $2
transpile() {
    rm -rf "$WORK/termina"
    mkdir -p "$WORK"
    # -L: the sources link to smp_tests/common (lib/test.fin)
    cp -RL "$TEST_DIR/termina" "$WORK/termina"
    # A platform the transpiler does not know yet: the one it knows in its
    # place (common/transpiler-platforms)
    known=$(awk -v p="$1" '$1 == p { print $2 }' "$HERE/common/transpiler-platforms")
    if [ -n "$known" ]; then
        sed -i -e "s/^platform: $1\$/platform: $known/" -e "s/^  $1:\$/  $known:/" \
            "$WORK/termina/$1/termina.yaml"
    fi
    if ! (cd "$WORK/termina/$1" && ${TERMINA:-termina} build) > "$WORK/$1.log" 2>&1 \
            || [ ! -d "$WORK/termina/$1/build" ]; then
        cat "$WORK/$1.log" >&2
        echo "[$test $1] the transpiler failed (log: $WORK/$1.log)" >&2
        exit 2
    fi
    rm -rf "$2"
    mkdir -p "$(dirname "$2")"
    cp -R "$WORK/termina/$1/build" "$2"
    rm -rf "$2/bin"
}

# Carries the change from $1 (old current) to $2 (new current) into $3
# (expected). Prints one line per file it touched; returns 1 on a conflict.
merge() {
    old=$1 new=$2 exp=$3 rc=0
    for f in $( (files "$old"; files "$new") | sort -u); do
        if [ -f "$old/$f" ] && [ -f "$new/$f" ] && cmp -s "$old/$f" "$new/$f"; then
            continue
        fi
        if [ ! -f "$new/$f" ]; then
            # Gone from the transpiler's output: gone from expected too,
            # unless expected changed it
            if [ -f "$exp/$f" ] && ! cmp -s "$old/$f" "$exp/$f"; then
                echo "  CONFLICT $f: no longer generated, but generated-expected changes it"
                rc=1
            else
                rm -f "$exp/$f"
                echo "  removed  $f"
            fi
        elif [ ! -f "$old/$f" ] || [ ! -f "$exp/$f" ]; then
            # New file: taken as generated, unless expected already has
            # another one
            if [ -f "$exp/$f" ] && ! cmp -s "$new/$f" "$exp/$f"; then
                echo "  CONFLICT $f: new in the transpiler's output, and different in generated-expected"
                rc=1
            else
                mkdir -p "$(dirname "$exp/$f")"
                cp "$new/$f" "$exp/$f"
                echo "  added    $f"
            fi
        elif git merge-file -q -L "generated-expected/$f" -L "generated-current/$f (before)" \
                -L "generated-current/$f (now)" "$exp/$f" "$old/$f" "$new/$f"; then
            echo "  merged   $f"
        else
            echo "  CONFLICT $f: see the <<<<<<< markers in generated-expected"
            rc=1
        fi
    done
    return $rc
}

status=0
for p in $platforms; do
    if [ ! -f "$TEST_DIR/termina/$p/termina.yaml" ]; then
        echo "no platform $p in $test/termina" >&2
        exit 2
    fi
    if [ "$cmd" != update ] && { [ ! -d "$CUR/$p" ] || [ ! -d "$EXP/$p" ]; }; then
        echo "$test has no generated-current/$p or generated-expected/$p: ./gen.sh update $test" >&2
        exit 2
    fi
    case $cmd in
    update)
        echo "[$test $p] transpiling"
        transpile "$p" "$WORK/new"
        if [ ! -d "$EXP/$p" ]; then
            # A new test or platform: expected starts as what is generated
            mkdir -p "$EXP"
            cp -R "$WORK/new" "$EXP/$p"
            echo "  new generated-expected/$p: a copy of generated-current, to edit"
        elif [ -d "$CUR/$p" ]; then
            merge "$CUR/$p" "$WORK/new" "$EXP/$p" || status=1
        else
            echo "  no generated-current/$p yet: written, generated-expected left as it is"
        fi
        rm -rf "${CUR:?}/$p"
        mkdir -p "$CUR"
        mv "$WORK/new" "$CUR/$p"
        ;;
    diff)
        echo "################ $test $p: generated-current (-) against generated-expected (+)"
        if [ -n "$quiet" ]; then
            (cd "$TEST_DIR" && diff -rq -x bin -x '.*' "generated-current/$p" "generated-expected/$p") || status=1
        else
            (cd "$TEST_DIR" && diff -ru -x bin -x '.*' "generated-current/$p" "generated-expected/$p") || status=1
        fi
        ;;
    check)
        if (cd "$TEST_DIR" && diff -rq -x bin -x '.*' "generated-current/$p" "generated-expected/$p") > /dev/null; then
            echo "[$test $p] the same: the transpiler generates what is expected"
        else
            echo "[$test $p] DIFFERENT: ./gen.sh diff $test $p"
            status=1
        fi
        ;;
    esac
done
exit $status
