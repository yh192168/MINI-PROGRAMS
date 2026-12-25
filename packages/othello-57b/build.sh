#!/bin/sh
set -eu
CDPATH= cd -- "$(dirname "$0")"
mkdir -p bin
nasm -f bin -o bin/othello-v23-57b.com src/othello_movegen_v23.asm
"${PYTHON:-python3}" tests/dos8086_test.py bin/othello-v23-57b.com scan-di-next
test "$(wc -c < bin/othello-v23-57b.com | tr -d ' ')" = 57
test "$(sha256sum bin/othello-v23-57b.com | cut -d ' ' -f1)" = a9dace255df585b3bc54e92a8198babebb5804fd81037aa83124f2b85ade4b1c
"${CC:-cc}" -std=c11 -Oz -flto -ffreestanding -fno-builtin -fno-ident -fno-stack-protector -fno-pie -fno-unwind-tables -fno-asynchronous-unwind-tables -fomit-frame-pointer -nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,src/elf-x86_64.ld -s src/linux_binary.c -o bin/othello-linux-binary
"${PYTHON:-python3}" src/minimize_elf.py bin/othello-linux-binary
"${PYTHON:-python3}" tests/binary_differential.py bin/othello-linux-binary
test -z "$(nm -u bin/othello-linux-binary)"
test "$(wc -c < bin/othello-linux-binary | tr -d ' ')" = 520
test "$(sha256sum bin/othello-linux-binary | cut -d ' ' -f1)" = 3d96cb43a62cf5dc5b5ec7bc4871c92d00b4417976ee4c1040c6f21a15f72927
echo "Othello package: 57-byte DOS COM and 520-byte Linux ELF verified"
