#!/bin/sh
set -eu
CDPATH= cd -- "$(dirname "$0")"
mkdir -p bin
"${CC:-cc}" -std=c11 -Os -flto -ffreestanding -fno-builtin -fno-ident -fno-stack-protector -fno-pie -fno-unwind-tables -fno-asynchronous-unwind-tables -fomit-frame-pointer -nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,src/elf-x86_64.ld -s src/linux_x86_64.c -o bin/calculator-linux-x86_64
"${PYTHON:-python3}" tests/test.py bin/calculator-linux-x86_64
test -z "$(nm -u bin/calculator-linux-x86_64)"
test "$(wc -c < bin/calculator-linux-x86_64 | tr -d ' ')" = 880
test "$(sha256sum bin/calculator-linux-x86_64 | cut -d ' ' -f1)" = e14942f01a5eab236484fedeb0b08266ea633e0f06fa83676a0f3f434f026400
echo "Calculator package: 880-byte static ELF verified"
