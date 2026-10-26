#!/bin/sh
# Runs the run.sh of every test and prints a summary.
cd "$(dirname "$0")"
failed=
for t in */run.sh; do
    ./"$t" || failed="$failed $(dirname "$t")"
done
if [ -n "$failed" ]; then
    echo "FAILED:$failed"
    exit 1
fi
echo "All tests passed"
