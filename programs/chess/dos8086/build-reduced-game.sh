#!/bin/sh
set -eu
HERE=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
OUT=${1:-"$HERE/build/reduced-chess.com"}
mkdir -p "$(dirname -- "$OUT")"
command -v nasm >/dev/null 2>&1 || {
    echo "NASM is required." >&2
    exit 1
}
nasm -f bin -o "$OUT" "$HERE/reduced_game.asm"
nasm -Ox -f bin -o "$OUT.ox" "$HERE/reduced_game.asm"
python3 "$HERE/reduced_game_test.py" "$OUT"
python3 "$HERE/reduced_game_test.py" "$OUT.ox"
printf 'Reduced-rules playable DOS COM default / -Ox sizes: '
wc -c "$OUT" "$OUT.ox"
if command -v sha256sum >/dev/null 2>&1; then sha256sum "$OUT" "$OUT.ox"; fi
