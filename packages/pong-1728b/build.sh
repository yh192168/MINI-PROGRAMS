#!/bin/sh
set -eu
CDPATH= cd -- "$(dirname "$0")"
mkdir -p bin build
CC="${CC:-cc}"
PYTHON="${PYTHON:-python3}"
"$CC" -std=c11 -O2 -Wall -Wextra -Wpedantic reference/pong.c tests/test.c -o build/pong-reference-tests
build/pong-reference-tests
"$CC" -std=c11 -Os -flto -fno-jump-tables -fomit-frame-pointer -ffreestanding -fno-builtin -fno-ident -fno-stack-protector -fno-pie -fno-unwind-tables -fno-asynchronous-unwind-tables -ffunction-sections -fdata-sections -nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,src/elf-x86_64.ld -s reference/pong.c tiny/linux_x86_64.c -o bin/pong-linux-x86_64
"$PYTHON" tests/tiny_terminal_test.py bin/pong-linux-x86_64
test -z "$(nm -u bin/pong-linux-x86_64)"
test "$(wc -c < bin/pong-linux-x86_64 | tr -d ' ')" = 1728
test "$(sha256sum bin/pong-linux-x86_64 | cut -d ' ' -f1)" = 6f684797446ebbc05153245a49765897b84bad04ce5f28cbb5130211113d0d3a
echo "Pong package: 1,728-byte static ELF verified"
