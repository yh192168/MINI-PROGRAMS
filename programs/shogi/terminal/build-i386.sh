#!/bin/sh
set -eu
HERE=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
ROOT=$(CDPATH= cd -- "$HERE/.." && pwd)
OUT=${1:-"$ROOT/mini-shogi-terminal-i386"}
CC=${CC:-cc}
mkdir -p "$(dirname -- "$OUT")"
cd "$ROOT"

"$CC" -m32 -Isrc -std=c11 -Oz -flto -fjump-tables -march=i386 \
  -fomit-frame-pointer \
  -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic \
  -ffreestanding -fno-builtin -fno-pie -fno-stack-protector \
  -fno-unwind-tables -fno-asynchronous-unwind-tables \
  -ffunction-sections -fdata-sections \
  -DMINI_SHOGI_MAILBOX -DMINI_SHOGI_MAILBOX_SHARED_DIRS \
  -DMINI_SHOGI_NO_MOVE_NUMBER -DMINI_SHOGI_PACKED_MOVE \
  -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_SHARE_MOVE_SEARCH \
  -DMINI_SHOGI_ASSUME_MOVE_CAPACITY -DMINI_SHOGI_TRUST_GENERATED_DROPS \
  -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_STATIC_ZERO_POSITION \
  -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER \
  -DMINI_SHOGI_FAST_GLYPH -DMINI_SHOGI_I386 \
  -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 \
  -mrtd \
  -DSHOGI_MAX_BOARD_MOVES=308 -DSHOGI_MAX_DROP_MOVES=523 -DSHOGI_MAX_MOVES=523 \
  -nostdlib -static -no-pie -Wl,-e,_start \
  -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,terminal/elf-i386.ld \
  terminal/tiny_terminal.c terminal/start-i386.S src/position.c src/movegen.c \
  -o "$OUT"
strip --strip-all "$OUT"
python3 terminal/minimize-elf32.py "$OUT"
test -z "$(nm -u "$OUT")"
python3 terminal/test.py "$OUT"
printf 'Linux i386 Shogi ELF: '
wc -c < "$OUT" | tr -d ' '
printf ' bytes\n'
sha256sum "$OUT"
