#!/bin/sh
set -eu

engine=${1:-./mini-shogi-search}
output=$(
    printf '%s\n' \
        'usi' \
        'isready' \
        'position startpos' \
        'go depth 1' \
        'quit' |
        "$engine"
)
printf '%s\n' "$output" | grep -F -x 'usiok' >/dev/null
printf '%s\n' "$output" | grep -F -x 'readyok' >/dev/null
count=$(printf '%s\n' "$output" | grep -c '^bestmove ' || true)
[ "$count" -eq 1 ]
printf '%s\n' "$output" |
    grep -E '^bestmove ([1-9][a-i][1-9][a-i]\+?|[PLNSGBR]\*[1-9][a-i])$' >/dev/null
printf '%s\n' 'Search profile protocol tests passed.'
