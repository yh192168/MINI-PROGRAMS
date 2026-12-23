#!/bin/sh
set -eu

engine=${1:-./mini-shogi-startpos}
if ! output=$(
    printf '%s\n' \
        'usi' \
        'isready' \
        'position startpos moves 7g7f 3c3d' \
        'go' \
        'position startpos' \
        'go' \
        'quit' |
        "$engine"
); then
    printf '%s\n' "Startpos-only engine process failed: $engine" >&2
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

require_line 'usiok'
require_line 'readyok'

bestmove_count=$(printf '%s\n' "$output" | grep -c '^bestmove ' || true)
if [ "$bestmove_count" -ne 2 ]; then
    printf '%s\n' "Expected two legal bestmove responses, got $bestmove_count" >&2
    printf '%s\n' "$output" >&2
    exit 1
fi

if ! printf '%s\n' "$output" |
    grep -E '^bestmove ([1-9][a-i][1-9][a-i]\+?|[PLNSGBR]\*[1-9][a-i])$' >/dev/null; then
    printf '%s\n' 'Startpos-only engine returned an invalid move.' >&2
    printf '%s\n' "$output" >&2
    exit 1
fi

printf '%s\n' 'Startpos-only protocol tests passed.'
