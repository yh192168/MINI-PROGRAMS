#!/bin/sh
set -eu
HERE=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
OUT=${1:-"$HERE/othello-game-v40.com"}
mkdir -p "$(dirname -- "$OUT")"
command -v nasm >/dev/null 2>&1 || { echo "NASM is required." >&2; exit 1; }
nasm -f bin -o "$OUT" "$HERE/othello_game_v40.asm"
printf 'DOS 8086 Othello game v40: '
wc -c < "$OUT" | tr -d ' '
printf ' bytes\n'
sha256sum "$OUT"
