#!/bin/sh
set -eu
CDPATH= cd -- "$(dirname "$0")"
mkdir -p bin
TMP=$(mktemp -d)
trap 'rm -rf "$TMP"' EXIT HUP INT TERM
nasm -f bin -o bin/shogi-ram-movegen-145b.com src/shogi_ram_movegen.asm
nasm -DTEST_MODE=1 -f bin -o "$TMP/shogi-ram-movegen-test.com" src/shogi_ram_movegen.asm
"$PYTHON" tests/dos8086_movegen_test.py bin/shogi-ram-movegen-145b.com "$TMP/shogi-ram-movegen-test.com"
test "$(wc -c < bin/shogi-ram-movegen-145b.com | tr -d ' ')" = 145
test "$(sha256sum bin/shogi-ram-movegen-145b.com | cut -d ' ' -f1)" = 31b9f209f283902b1a9597abb49308ad6d9f20c1d6bf4b76a902587c85461fc8
echo "Shogi package: 145-byte DOS COM verified"
