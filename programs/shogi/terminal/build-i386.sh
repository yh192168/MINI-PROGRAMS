#!/bin/sh
set -eu
HERE=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
ROOT=$(CDPATH= cd -- "$HERE/.." && pwd)
OUT=${1:-"$ROOT/mini-shogi-terminal-i386"}
CC=${CC:-cc}
mkdir -p "$(dirname -- "$OUT")"
cd "$ROOT"
"$CC" -m32 -Isrc -std=c11 -Oz -flto -fno-jump-tables \
  -fno-tree-dominator-opts -fno-tree-tail-merge -fomit-frame-pointer \
  -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic \
  -ffreestanding -fno-builtin -fno-pie -fno-stack-protector \
  -fno-unwind-tables -fno-asynchronous-unwind-tables \
  -ffunction-sections -fdata-sections \
  -DMINI_SHOGI_MAILBOX -DMINI_SHOGI_MAILBOX_SHARED_DIRS \
  -DMINI_SHOGI_NO_MOVE_NUMBER -DMINI_SHOGI_PACKED_MOVE \
  -DMINI_SHOGI_I386 -DSHOGI_MAX_MOVES=523 \
  -nostdlib -static -no-pie -Wl,-e,_start \
  -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,terminal/elf-i386.ld \
  terminal/tiny_terminal.c terminal/start-i386.S src/position.c src/movegen.c \
  -o "$OUT"
test -z "$("$CC" -m32 -print-prog-name=nm 2>/dev/null | xargs -r echo)" || true
strip --strip-all "$OUT"
python3 terminal/minimize-elf32.py "$OUT"
python3 terminal/test.py "$OUT"
test -z "$(nm -u "$OUT")"
printf 'Linux i386 stripped executable: '
wc -c < "$OUT" | tr -d ' '
printf ' bytes\n'
sha256sum "$OUT"
