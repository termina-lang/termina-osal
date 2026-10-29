#!/bin/sh
# Generates termina/<platform>/build from the Termina sources with today's
# transpiler, for every platform of the test. termina/<platform>/build is the
# reference: never edit it. The changes to it live in smp_patch/patches (see
# smp_patch/changes.txt).
set -eu
cd "$(dirname "$0")/termina"
for y in */termina.yaml; do
    p=$(dirname "$y")
    echo "[$p] termina build"
    (cd "$p" && ${TERMINA:-termina} build)
done
