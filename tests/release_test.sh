#!/bin/sh
set -eu

engine=${1:-./mini-shogi}
if ! output=$(
    printf '%s\n' \
        'usi' \
        'isready' \
        'position startpos' \
        'go' \
        'board' \
        'result' \
        'declare' \
        'quit' |
        "$engine"
); then
    printf '%s\n' "Tiny engine process failed: $engine" >&2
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
require_line 'id author YH192-Studio'
require_line 'usiok'
require_line 'readyok'

bestmove_count=$(printf '%s\n' "$output" | grep -c '^bestmove ' || true)
if [ "$bestmove_count" -ne 1 ]; then
    printf '%s\n' "Expected exactly one bestmove, got $bestmove_count" >&2
    printf '%s\n' "$output" >&2
    exit 1
fi

if ! printf '%s\n' "$output" |
    grep -E '^bestmove ([1-9][a-i][1-9][a-i]\+?|[PLNSGBR]\*[1-9][a-i])
    grep -E '^(game result|game declaration|  9 8 7|side to move:)' >/dev/null; then
    printf '%s\n' 'Debug-only output was found in the tiny executable.' >&2
    printf '%s\n' "$output" >&2
    exit 1
fi

printf '%s\n' 'Tiny release protocol tests passed.'
 >/dev/null; then
    printf '%s\n' 'The tiny engine returned an invalid bestmove line:' >&2
    printf '%s\n' "$output" >&2
    exit 1
fi

if printf '%s\n' "$output" |
    grep -E '^(game result|game declaration|  9 8 7|side to move:)' >/dev/null; then
    printf '%s\n' 'Debug-only output was found in the tiny executable.' >&2
    printf '%s\n' "$output" >&2
    exit 1
fi

printf '%s\n' 'Tiny release protocol tests passed.'
