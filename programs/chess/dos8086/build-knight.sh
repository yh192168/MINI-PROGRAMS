#!/bin/sh
set -eu
HERE=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
OUT=${1:-"$HERE/build/knight-moves.bin"}
PRE="$OUT.preloaded"
mkdir -p "$(dirname -- "$OUT")"
command -v nasm >/dev/null 2>&1 || {
    echo "NASM is required." >&2
    exit 1
}
nasm -f bin -o "$OUT" "$HERE/knight_moves.asm"
nasm -Ox -f bin -o "$OUT.ox" "$HERE/knight_moves.asm"
cmp "$OUT" "$OUT.ox"
SIZE=$(wc -c < "$OUT" | tr -d '[:space:]')
test "$SIZE" = 35 || {
    echo "Unexpected standard size: $SIZE (expected 35)" >&2
    exit 1
}
nasm -f bin -o "$PRE" "$HERE/knight_moves_preloaded.asm"
nasm -Ox -f bin -o "$PRE.ox" "$HERE/knight_moves_preloaded.asm"
cmp "$PRE" "$PRE.ox"
PRE_SIZE=$(wc -c < "$PRE" | tr -d '[:space:]')
test "$PRE_SIZE" = 27 || {
    echo "Unexpected preloaded size: $PRE_SIZE (expected 27)" >&2
    exit 1
}
printf '8086 knight generator standard: %s bytes\n' "$SIZE"
printf '8086 knight generator preloaded: %s bytes\n' "$PRE_SIZE"
if command -v sha256sum >/dev/null 2>&1; then sha256sum "$OUT" "$PRE"; fi
python3 "$HERE/knight_moves_test.py" "$OUT" standard
python3 "$HERE/knight_moves_test.py" "$PRE" preloaded
