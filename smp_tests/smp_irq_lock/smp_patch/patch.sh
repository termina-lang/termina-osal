#!/bin/sh
# ./patch.sh        Copies ../termina/build to build/ and applies patches/.
#                   patches/<path>.patch changes build/<path>, for example
#                   patches/main.c.patch changes build/main.c.
#                   Refuses to run if build/ has edits not saved to patches/.
#
# ./patch.sh save   The other way round: writes patches/ from the files you
#                   edited by hand in build/ (one patch per file that differs
#                   from ../termina/build).
set -eu

HERE=$(cd "$(dirname "$0")" && pwd)
GENERATED=$HERE/../termina/build
COMMON=$HERE/../../common

# Writes ../termina/build with patches/ applied into the folder $1
patched_copy() {
    rm -rf "$1"
    cp -R "$GENERATED" "$1"
    rm -rf "$1/bin"
    (cd "$HERE/patches" && find . -name '*.patch' | sort) | while read -r p; do
        target=${p%.patch}
        patch -s "$1/$target" "$HERE/patches/$p"
        echo "patched ${target#./}"
    done
}

case ${1:-apply} in

apply)
    if [ -d "$HERE/build" ]; then
        check=$(mktemp -d)
        patched_copy "$check/build" > /dev/null
        if ! diff -rq -x bin -x test_support.c "$check/build" "$HERE/build" > /dev/null; then
            rm -rf "$check"
            echo "build/ has edits that are not in patches/:" >&2
            echo "  run './patch.sh save' to keep them, or delete build/ to drop them" >&2
            exit 1
        fi
        rm -rf "$check"
    fi
    patched_copy "$HERE/build"
    # Test helpers: compiled by the generated Makefile with the rest
    cp "$COMMON/test_support.c" "$HERE/build/"
    ;;

save)
    rm -rf "$HERE/patches"
    mkdir -p "$HERE/patches"
    (cd "$GENERATED" && find . -type f -not -path './bin/*' | sort) | while read -r f; do
        if ! cmp -s "$GENERATED/$f" "$HERE/build/$f"; then
            mkdir -p "$HERE/patches/$(dirname "$f")"
            diff -u --label "termina/build/${f#./}" --label "smp_patch/build/${f#./}" \
                "$GENERATED/$f" "$HERE/build/$f" > "$HERE/patches/$f.patch" || true
            echo "saved patches/${f#./}.patch"
        fi
    done
    ;;

*)
    sed -n '2,10s/^# \{0,1\}//p' "$0"
    exit 2
    ;;

esac
