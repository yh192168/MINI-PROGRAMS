#!/bin/sh
set -eu
CDPATH= cd -- "$(dirname "$0")"
mkdir -p bin build
CC="${CC:-cc}"
PYTHON="${PYTHON:-python3}"
"$CC" -std=c11 -O2 -Wall -Wextra -Wpedantic reference/chess.c reference/main.c -o build/chess-reference
"$CC" -std=c11 -O2 -Wall -Wextra -Wpedantic reference/chess.c tests/test.c -o build/chess-reference-tests
build/chess-reference-tests
"$CC" -std=c11 -Os -flto -fno-jump-tables -fomit-frame-pointer -fvisibility=hidden -ffreestanding -fno-builtin -fno-ident -fno-stack-protector -fno-pie -fno-unwind-tables -fno-asynchronous-unwind-tables -ffunction-sections -fdata-sections -nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,src/elf-x86_64.ld -s reference/chess.c tiny/linux_x86_64.c -o bin/chess-linux-x86_64
"$PYTHON" tests/tiny_protocol_test.py bin/chess-linux-x86_64 build/chess-reference
test -z "$(nm -u bin/chess-linux-x86_64)"
test "$(wc -c < bin/chess-linux-x86_64 | tr -d ' ')" = 4248
test "$(sha256sum bin/chess-linux-x86_64 | cut -d ' ' -f1)" = b0296e2c41ba3553f4bca73a15a011f931cec7b6766b0af28cebfcc2a50e3f69
echo "Chess package: 4,248-byte static ELF verified"
