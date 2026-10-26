#!/bin/sh
# Applies the patches, builds smp_patch/build against this OSAL, runs it on
# TSIM and checks expected.txt.
TEST_DIR=$(cd "$(dirname "$0")" && pwd)
PLATFORM=rtems5-leon3sf-nexysa7
CPUS=1
SECONDS=5
export TEST_DIR PLATFORM CPUS SECONDS
exec "$TEST_DIR/../common/run_test.sh"
