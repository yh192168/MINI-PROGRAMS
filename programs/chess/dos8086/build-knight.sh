#!/bin/sh
set -eu
HERE=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
OUT=${1:-"$HERE/build/knight-moves.bin"}
DIR=$(dirname -- "$OUT")
BASE=$(basename -- "$OUT")
mkdir -p "$DIR"

command -v nasm >/dev/null 2>&1 || {
    echo "NASM is required." >&2
    exit 1
}
build_one() {
    source=$1
    target=$2
    expected=$3
    mode=$4
    nasm -f bin -o "$target" "$HERE/$source"
    nasm -Ox -f bin -o "$target.ox" "$HERE/$source"
    cmp "$target" "$target.ox"
    size=$(wc -c < "$target" | tr -d '[:space:]')
    test "$size" = "$expected" || {
        echo "Unexpected size for $source: $size (expected $expected)" >&2
        exit 1
    }
    printf '%s: %s bytes\n' "$mode" "$size"
    python3 "$HERE/knight_moves_test.py" "$target" "$mode"
}

build_one knight_moves.asm "$OUT" 35 standard
build_one knight_moves_preloaded.asm "$OUT.preloaded" 27 preloaded
build_one knight_moves_border.asm "$OUT.border" 31 border
build_one knight_moves_border_preloaded.asm "$OUT.border-preloaded" 23 border-preloaded
build_one knight_moves_border_fallthrough.asm "$OUT.fallthrough" 22 fallthrough

if command -v sha256sum >/dev/null 2>&1; then
    sha256sum "$OUT" "$OUT.preloaded" "$OUT.border" "$OUT.border-preloaded"
fi
