#!/bin/sh
set -eu
HERE=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
OUT=${1:-"$HERE/othello-game-v31.com"}
mkdir -p "$(dirname -- "$OUT")"
command -v nasm >/dev/null 2>&1 || { echo "NASM is required." >&2; exit 1; }
nasm -f bin -o "$OUT" "$HERE/othello_game_v31.asm"
printf 'DOS 8086 Othello game v31: '
wc -c < "$OUT" | tr -d ' '
printf ' bytes\n'
test "$(wc -c < "$OUT" | tr -d " ")" = 226 || { echo "Expected 226 bytes." >&2; exit 1; }
sha256sum "$OUT"
