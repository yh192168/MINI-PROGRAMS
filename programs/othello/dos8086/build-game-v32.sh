#!/bin/sh
set -eu
HERE=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
OUT=${1:-"$HERE/othello-game-v32.com"}
mkdir -p "$(dirname -- "$OUT")"
command -v nasm >/dev/null 2>&1 || { echo "NASM is required." >&2; exit 1; }
nasm -f bin -o "$OUT" "$HERE/othello_game_v32.asm"
printf 'DOS 8086 Othello game v32: '
wc -c < "$OUT" | tr -d ' '
printf ' bytes\n'
test "$(wc -c < "$OUT" | tr -d " ")" = 224 || { echo "Expected 224 bytes." >&2; exit 1; }
sha256sum "$OUT"
