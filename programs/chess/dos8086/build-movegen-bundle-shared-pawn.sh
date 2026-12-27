#!/bin/sh
set -eu
HERE=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
OUT=${1:-"$HERE/build/movegen-shared-pawn.bin"}
mkdir -p "$(dirname -- "$OUT")"
command -v nasm >/dev/null 2>&1 || {
    echo "NASM is required." >&2
    exit 1
}
nasm -f bin -o "$OUT" "$HERE/movegen_bundle_shared_pawn.asm"
nasm -Ox -f bin -o "$OUT.ox" "$HERE/movegen_bundle_shared_pawn.asm"
cmp "$OUT" "$OUT.ox"
SIZE=$(wc -c < "$OUT" | tr -d '[:space:]')
test "$SIZE" = 83 || {
    echo "Unexpected bundle size: $SIZE (expected 83)" >&2
    exit 1
}
printf 'Shared-pawn pseudo-legal movegen bundle: %s bytes\n' "$SIZE"
if command -v sha256sum >/dev/null 2>&1; then sha256sum "$OUT"; fi
python3 "$HERE/movegen_bundle_shared_pawn_test.py" "$OUT"
