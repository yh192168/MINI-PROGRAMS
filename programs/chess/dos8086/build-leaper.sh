#!/bin/sh
set -eu
HERE=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
OUT=${1:-"$HERE/build/leaper-moves.bin"}
mkdir -p "$(dirname -- "$OUT")"
command -v nasm >/dev/null 2>&1 || {
    echo "NASM is required." >&2
    exit 1
}
nasm -f bin -o "$OUT" "$HERE/leaper_moves.asm"
nasm -Ox -f bin -o "$OUT.ox" "$HERE/leaper_moves.asm"
cmp "$OUT" "$OUT.ox"
SIZE=$(wc -c < "$OUT" | tr -d '[:space:]')
test "$SIZE" = 35 || {
    echo "Unexpected size: $SIZE (expected 35)" >&2
    exit 1
}
printf 'Shared knight/king generator: %s bytes\n' "$SIZE"
if command -v sha256sum >/dev/null 2>&1; then sha256sum "$OUT"; fi
python3 "$HERE/leaper_moves_test.py" "$OUT"

BORDER="$OUT.border"
nasm -f bin -o "$BORDER" "$HERE/leaper_moves_border.asm"
nasm -Ox -f bin -o "$BORDER.ox" "$HERE/leaper_moves_border.asm"
cmp "$BORDER" "$BORDER.ox"
BORDER_SIZE=$(wc -c < "$BORDER" | tr -d '[:space:]')
test "$BORDER_SIZE" = 31 || {
    echo "Unexpected border image size: $BORDER_SIZE (expected 31)" >&2
    exit 1
}
printf 'Border-padded shared knight/king generator: %s bytes\n' "$BORDER_SIZE"
if command -v sha256sum >/dev/null 2>&1; then sha256sum "$BORDER"; fi
python3 "$HERE/leaper_moves_border_test.py" "$BORDER"
