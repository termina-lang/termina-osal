#!/bin/sh
# ./patch.sh [<platform>]     Copies ../termina/<platform>/build to
#                             build/<platform> and applies patches/.
#                             patches/<path>.patch changes build/<platform>/<path>,
#                             for example patches/main.c.patch changes
#                             build/<platform>/main.c. The same patches serve
#                             every platform. Without a platform: all the
#                             platforms of the test (the folders of ../termina
#                             with a termina.yaml).
#                             Refuses to run if build/<platform> has edits not
#                             saved to patches/.
#
# ./patch.sh save <platform>  The other way round: writes patches/ from the
#                             files you edited by hand in build/<platform> (one
#                             patch per file that differs from
#                             ../termina/<platform>/build), and applies the
#                             new patches to the builds of the other platforms.
set -eu

HERE=$(cd "$(dirname "$0")" && pwd)
TERMINA=$HERE/../termina
COMMON=$HERE/../../common

# Platforms of the test
platforms() {
    for y in "$TERMINA"/*/termina.yaml; do
        basename "$(dirname "$y")"
    done
}

# Writes ../termina/$1/build with patches/ applied into the folder $2
patched_copy() {
    rm -rf "$2"
    mkdir -p "$(dirname "$2")"
    cp -R "$TERMINA/$1/build" "$2"
    rm -rf "$2/bin"
    (cd "$HERE/patches" && find . -name '*.patch' | sort) | while read -r p; do
        target=${p%.patch}
        patch -s "$2/$target" "$HERE/patches/$p"
        echo "patched $1/${target#./}"
    done
}

# Succeeds if build/$1 is missing or holds exactly patches/ applied
is_clean() {
    [ -d "$HERE/build/$1" ] || return 0
    check=$(mktemp -d)
    patched_copy "$1" "$check/build" > /dev/null
    if diff -rq -x bin -x test_support.c "$check/build" "$HERE/build/$1" > /dev/null; then
        rm -rf "$check"
        return 0
    fi
    rm -rf "$check"
    return 1
}

apply() {
    if [ ! -f "$TERMINA/$1/termina.yaml" ]; then
        echo "no platform $1 in ../termina" >&2
        exit 2
    fi
    if ! is_clean "$1"; then
        echo "build/$1 has edits that are not in patches/:" >&2
        echo "  run './patch.sh save $1' to keep them, or delete build/$1 to drop them" >&2
        exit 1
    fi
    rebuild "$1"
}

# Recreates build/$1 from patches/, without checking it first
rebuild() {
    patched_copy "$1" "$HERE/build/$1"
    # Test helpers: compiled by the generated Makefile with the rest
    cp "$COMMON/test_support.c" "$HERE/build/$1/"
}

case ${1:-} in

save)
    p=${2:?usage: ./patch.sh save <platform>}
    generated=$TERMINA/$p/build
    # The builds of the other platforms get the new patches too, so they must
    # not hold edits of their own
    others=
    for o in $(platforms); do
        [ "$o" = "$p" ] && continue
        if ! is_clean "$o"; then
            echo "build/$o has edits that are not in patches/ either: save one platform at a time" >&2
            exit 1
        fi
        if [ -d "$HERE/build/$o" ]; then
            others="$others $o"
        fi
    done
    rm -rf "$HERE/patches"
    mkdir -p "$HERE/patches"
    (cd "$generated" && find . -type f -not -path './bin/*' | sort) | while read -r f; do
        if ! cmp -s "$generated/$f" "$HERE/build/$p/$f"; then
            mkdir -p "$HERE/patches/$(dirname "$f")"
            diff -u --label "termina/build/${f#./}" --label "smp_patch/build/${f#./}" \
                "$generated/$f" "$HERE/build/$p/$f" > "$HERE/patches/$f.patch" || true
            echo "saved patches/${f#./}.patch"
        fi
    done
    # Checked clean above, against the patches they were made with
    for o in $others; do
        rebuild "$o" > /dev/null
        echo "reapplied to build/$o"
    done
    ;;

-h|--help)
    sed -n '2,17s/^# \{0,1\}//p' "$0"
    ;;

'')
    for p in $(platforms); do
        apply "$p"
    done
    ;;

*)
    apply "$1"
    ;;

esac
