#!/bin/sh
set -eu
HERE=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
OUT=${1:-"$HERE/build/ray-moves.bin"}
mkdir -p "$(dirname -- "$OUT")"
command -v nasm >/dev/null 2>&1 || {
    echo "NASM is required." >&2
    exit 1
}
nasm -f bin -o "$OUT" "$HERE/ray_moves.asm"
nasm -Ox -f bin -o "$OUT.ox" "$HERE/ray_moves.asm"
cmp "$OUT" "$OUT.ox"
SIZE=$(wc -c < "$OUT" | tr -d '[:space:]')
test "$SIZE" = 36 || {
    echo "Unexpected size: $SIZE (expected 36)" >&2
    exit 1
}
printf 'Shared bishop/rook/queen ray generator: %s bytes\n' "$SIZE"
if command -v sha256sum >/dev/null 2>&1; then sha256sum "$OUT"; fi
python3 "$HERE/ray_moves_test.py" "$OUT"
