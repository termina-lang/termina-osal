#!/bin/sh
# ./explain.sh <prints.txt> <run log>   Prints the lines of the test protocol
# of a run log (PASS, FAIL, LOG, DONE, NOTE, BENCH), in the order they came,
# each followed by what it means according to prints.txt. run_test.sh calls
# it with PRINT=1; it also works on any older run log.
#
# prints.txt, one line per output line of the test:
#   ABOUT <text>         printed first: what the test does
#   PASS <tag> <text>    also used, as "check failed: <text>", for FAIL <tag>
#   LOG <tag> <text>     {v} is replaced by the value of the line
#   DONE <id> <text>
#   NOTE <tag> <text>    {v} is replaced by the value of the line
#   BENCH <tag> <text>
# Lines starting with # are comments.
set -eu
tr -d '\r' < "$2" | awk -v table="$1" '
    BEGIN {
        while ((getline line < table) > 0) {
            if (line ~ /^#/ || line ~ /^[ \t]*$/) continue
            n = split(line, f, /[ \t]+/)
            if (f[1] == "ABOUT") {
                sub(/^ABOUT[ \t]+/, "", line)
                print line
                continue
            }
            text = line
            sub(/^[A-Z]+[ \t]+[0-9]+[ \t]+/, "", text)
            meaning[f[1] " " f[2]] = text
        }
        print ""
    }
    /^(PASS|FAIL|LOG|DONE|NOTE|BENCH) [0-9]+/ {
        key = $1 " " $2
        text = ""
        if ($1 == "FAIL") {
            if (("PASS " $2) in meaning) text = "check failed: " meaning["PASS " $2]
        } else if (key in meaning) {
            text = meaning[key]
        }
        gsub(/\{v\}/, $3, text)
        if (text == "") print $0
        else printf "%-32s %s\n", $0, text
    }'
