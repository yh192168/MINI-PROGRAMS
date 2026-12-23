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
        'position sfen K3R4/9/9/9/9/9/9/3p1p3/3pkp3 w g 1' \
        'go' \
        'position sfen 1k7/1P7/RGR6/9/9/9/9/9/8K w - 1' \
        'go' \
        'position startpos moves 7g7f 7g7f' \
        'go' \
        'position startpos' \
        'go infinite' \
        'stop' \
        'quit' |
        "$engine"
)

require_line()
{
    printf '%s\n' "$output" | grep -F -x "$1" >/dev/null
}

require_line 'id name MINI-SHOGI'
require_line 'id author YH192-Studio'
require_line 'usiok'
require_line 'readyok'
require_line 'bestmove G*5b'
require_line 'bestmove resign'
require_line 'info string invalid position'

bestmove_count=$(printf '%s\n' "$output" | grep -c '^bestmove ')
[ "$bestmove_count" -eq 6 ]

printf '%s\n' "$output" |
    grep -E '^bestmove [1-9][a-i][1-9][a-i]\+?$' >/dev/null

printf '%s\n' 'USI protocol tests passed.'
