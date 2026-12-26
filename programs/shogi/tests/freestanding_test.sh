#!/bin/sh
set -eu

engine=${1:-./mini-shogi-freestanding}

if ! output=$(
    printf '%s\n' \
        'usi' \
        'isready' \
        'position startpos moves 7g7f 3c3d' \
        'go' \
        'usinewgame' \
        'position startpos' \
        'go' \
        'quit' |
        "$engine"
); then
    printf '%s\n' "Freestanding engine failed: $engine" >&2
    exit 1
fi

require_line()
{
    if ! printf '%s\n' "$output" | grep -F -x "$1" >/dev/null; then
        printf '%s\n' "Missing expected line: $1" >&2
        printf '%s\n' "$output" >&2
        exit 1
    fi
}

require_line 'id name MINI-SHOGI'
require_line 'usiok'
require_line 'readyok'

count=$(printf '%s\n' "$output" | grep -c '^bestmove ' || true)
if [ "$count" -ne 2 ]; then
    printf '%s\n' "Expected two bestmove responses, got $count" >&2
    printf '%s\n' "$output" >&2
    exit 1
fi

if ! printf '%s\n' "$output" |
    grep -E '^bestmove ([1-9][a-i][1-9][a-i]\+?|[PLNSGBR]\*[1-9][a-i])$' >/dev/null; then
    printf '%s\n' 'Freestanding engine returned an invalid move.' >&2
    printf '%s\n' "$output" >&2
    exit 1
fi

invalid_output=$(
    printf '%s\n' \
        'position sfen 4k4/9/9/9/9/9/9/9/4K4 b - 1' \
        'go' \
        'quit' |
        "$engine"
)
if ! printf '%s\n' "$invalid_output" |
    grep -F -x 'info string invalid position' >/dev/null; then
    printf '%s\n' 'Freestanding engine did not reject arbitrary SFEN input.' >&2
    printf '%s\n' "$invalid_output" >&2
    exit 1
fi
if ! printf '%s\n' "$invalid_output" |
    grep -F -x 'bestmove resign' >/dev/null; then
    printf '%s\n' 'Freestanding engine did not resign on invalid position.' >&2
    printf '%s\n' "$invalid_output" >&2
    exit 1
fi

invalid_move_output=$(
    printf '%s\n' \
        'position startpos moves 7g7e' \
        'go' \
        'quit' |
        "$engine"
)
if ! printf '%s\n' "$invalid_move_output" |
    grep -F -x 'info string invalid position' >/dev/null; then
    printf '%s\n' 'Freestanding engine accepted an illegal external USI move.' >&2
    printf '%s\n' "$invalid_move_output" >&2
    exit 1
fi

printf '%s\n' 'Freestanding Linux protocol tests passed.'
