#!/bin/sh
set -eu
HERE=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
OUT=${1:-"$HERE/othello-game-v24-test.com"}
mkdir -p "$(dirname -- "$OUT")"
command -v nasm >/dev/null 2>&1 || { echo "NASM is required." >&2; exit 1; }
nasm -DTEST_FILE_INPUT=1 -f bin -o "$OUT" "$HERE/othello_game_v24.asm"
printf 'DOS 8086 Othello v24 test image: '
wc -c < "$OUT" | tr -d ' '
printf ' bytes (test I/O included)\n'
sha256sum "$OUT"
