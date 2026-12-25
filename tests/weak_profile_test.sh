#!/bin/sh
set -eu

engine=${1:-./mini-shogi}
output=$(
    printf '%s\n' \
        'usi' \
        'isready' \
        'usinewgame' \
        'position startpos' \
        'go' \
        'position startpos moves 7g7f 3c3d' \
        'go' \
        'position sfen 4k4/9/9/9/9/9/9/9/4K4 b - 1' \
        'go' \
        'quit' |
        "$engine"
)

printf '%s\n' "$output" | grep -F -x 'usiok' >/dev/null
printf '%s\n' "$output" | grep -F -x 'readyok' >/dev/null
count=$(printf '%s\n' "$output" | grep -c '^bestmove ' || true)
[ "$count" -eq 3 ]

if ! printf '%s\n' "$output" |
    grep -E '^bestmove ([1-9][a-i][1-9][a-i]\+?|[PLNSGBR]\*[1-9][a-i])$' >/dev/null; then
    printf '%s\n' 'No syntactically valid USI action found.' >&2
    printf '%s\n' "$output" >&2
    exit 1
fi

printf '%s\n' 'Weak full-rules player tests passed.'
