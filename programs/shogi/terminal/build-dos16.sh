#!/bin/sh
set -eu
HERE=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
ROOT=$(CDPATH= cd -- "$HERE/.." && pwd)
OUT=${1:-"$ROOT/mini-shogi-terminal-dos16.com"}
CC=${CC:-ia16-elf-gcc}
mkdir -p "$(dirname -- "$OUT")"
cd "$ROOT"
command -v "$CC" >/dev/null 2>&1 || {
  echo "IA-16 GCC is required (gcc-ia16-elf)." >&2
  exit 1
}

# IA-16 GCC's native DOS tiny model emits a raw COM executable.
# It places code and data in one 64 KiB segment; no MZ/ELF header is needed.
"$CC" -Isrc -std=gnu11 -Os -march=i8086 -mcmodel=tiny -mmsdos \
  -fno-jump-tables -fno-inline-small-functions -fomit-frame-pointer \
  -mregparmcall \
  -fno-ident -fno-stack-protector -fno-pic -fno-pie \
  -ffreestanding -fno-builtin -ffunction-sections -fdata-sections \
  -DMINI_SHOGI_DOS16 -DMINI_SHOGI_MAILBOX -DMINI_SHOGI_MAILBOX_SHARED_DIRS \
  -DMINI_SHOGI_NO_MOVE_NUMBER -DMINI_SHOGI_PACKED_MOVE \
  -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_SHARE_MOVE_SEARCH \
  -DMINI_SHOGI_ASSUME_MOVE_CAPACITY -DMINI_SHOGI_TRUST_GENERATED_DROPS \
  -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DSHOGI_MAX_BOARD_MOVES=308 -DSHOGI_MAX_DROP_MOVES=523 -DSHOGI_MAX_MOVES=523 \
  -nostdlib -static -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none \
  terminal/tiny_terminal.c terminal/start-dos16.S src/position.c src/movegen.c \
  -o "$OUT"
test -s "$OUT"
bytes=$(wc -c < "$OUT" | tr -d ' ')
test "$bytes" -lt 65536
printf '8086 DOS COM Shogi executable: %s bytes\n' "$bytes"
sha256sum "$OUT"
file "$OUT"
