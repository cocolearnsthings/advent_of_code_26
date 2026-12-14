#!/bin/sh
set -eu

program=$1
case "$2" in
    test)  lines=1 ;;
    part1) lines=2 ;;
    part2) lines=3 ;;
    *) echo "Unknown stage '$2'. Use test, part1 or part2." >&2; exit 2 ;;
esac

check() {
    input=$1
    expected=$(printf '%s\n' "$2" "$3" "$4" | head -n "$lines")
    output=$(printf '%s' "$input" | "$program")
    actual=$(printf '%s\n' "$output" | head -n "$lines")
    if [ "$actual" != "$expected" ]; then
        printf 'Input [%s]\nExpected output through line %s\n%s\nGot\n%s\n' \
            "$input" "$lines" "$expected" "$actual" >&2
        exit 1
    fi
}

# Each case lists the final altitude, highest altitude and first move below zero.
check '+4 -1 +3 -6 -2 +3' 1 6 5
check '' 0 0 0
check '-3 -1 -2' -6 0 1
check '+2 -2 0 +2' 2 2 0
check '+1 -2 +5 -7' -3 4 2
check '+2000000000 +2000000000' 4000000000 4000000000 0

printf 'All six cases passed for %s. Checked output through line %s.\n' "$2" "$lines"
