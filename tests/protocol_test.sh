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
        'result' \
        'go' \
        'position sfen 4k4/9/9/9/9/9/9/9/4K4 b - 1 moves 5i5h 5a5b 5h5i 5b5a 5i5h 5a5b 5h5i 5b5a 5i5h 5a5b 5h5i 5b5a' \
        'result' \
        'position sfen 4k4/5R3/9/9/9/9/9/9/K8 b - 1 moves 4b5b 5a4a 5b4b 4a5a 4b5b 5a4a 5b4b 4a5a 4b5b 5a4a 5b4b 4a5a' \
        'result' \
        'position sfen K3R4/9/9/9/9/9/9/3p1p3/3pkp3 w g 1' \
        'go' \
        'position sfen 1k7/1P7/RGR6/9/9/9/9/9/8K w - 1' \
        'go' \
        'position startpos moves 7g7f 7g7f' \
        'go' \
        'position startpos' \
        'go infinite' \
        'stop' \
        'position sfen GGGG1GGGG/GG7/4K4/9/9/9/9/9/4k4 b RB11P 1' \
        'declare' \
        'position sfen GGGG1GGGG/GG7/4K4/9/9/9/9/9/4k4 b RB11P 501' \
        'result' \
        'quit' |
        "$engine"
)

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
require_line 'game result ongoing'
require_line 'game result repetition-draw'
require_line 'game declaration win'
require_line 'game result impasse-candidate'
require_line 'game result black-loses-perpetual-check'
if ! printf '%s\n' "$output" | grep -E -x 'bestmove [PLNSGBR]\*[1-9][a-i]' >/dev/null; then
    printf '%s\n' 'Missing a syntactically valid USI drop response' >&2
    printf '%s\n' "$output" >&2
    exit 1
fi
require_line 'bestmove resign'
require_line 'info string invalid position'

bestmove_count=$(printf '%s\n' "$output" | grep -c '^bestmove ')
if [ "$bestmove_count" -ne 6 ]; then
    printf '%s\n' "Expected 6 bestmove responses, got $bestmove_count" >&2
    printf '%s\n' "$output" >&2
    exit 1
fi

printf '%s\n' "$output" |
    grep -E '^bestmove [1-9][a-i][1-9][a-i]\+?$' >/dev/null

printf '%s\n' 'USI protocol tests passed.'
