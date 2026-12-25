#!/bin/sh
set -eu
CDPATH= cd -- "$(dirname "$0")"
mkdir -p bin
nasm -f bin -o bin/standalone-direct-vga-512b.img src/boot.asm
nasm -f bin -o bin/standalone-bios-tty-512b.img src/boot_bios_tty.asm
"${PYTHON:-python3}" tests/test_boot.py bin/standalone-direct-vga-512b.img
"${PYTHON:-python3}" tests/test_bios_tty.py bin/standalone-bios-tty-512b.img
test "$(wc -c < bin/standalone-direct-vga-512b.img | tr -d ' ')" = 512
test "$(wc -c < bin/standalone-bios-tty-512b.img | tr -d ' ')" = 512
test "$(sha256sum bin/standalone-direct-vga-512b.img | cut -d ' ' -f1)" = 411a290aa089b7e8a5665cdcb36f65ee7bff92f9a040ff37dd2aa88fe9e0bad3
test "$(sha256sum bin/standalone-bios-tty-512b.img | cut -d ' ' -f1)" = ffcbe5ee47904ee9fa596dd7119faf9ce06352411cdb12db19369e28a33de004
echo "Standalone package: both 512-byte BIOS boot sectors verified"
