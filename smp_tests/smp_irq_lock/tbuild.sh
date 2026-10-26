#!/bin/sh
# Generates termina/build from the Termina sources with today's transpiler.
# termina/build is the reference: never edit it. The changes to it live in
# smp_patch/patches (see smp_patch/changes.txt).
set -eu
cd "$(dirname "$0")/termina"
${TERMINA:-termina} build
