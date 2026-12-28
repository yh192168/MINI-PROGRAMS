#!/usr/bin/env bash
set -uo pipefail

CC=${CC:-ia16-elf-gcc}
OUT_DIR=${OUT_DIR:-build/dos16-matrix}
HOST=${1:-}
mkdir -p "$OUT_DIR"
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
cd "$ROOT"

if [ -z "$HOST" ] || [ ! -x "$HOST" ]; then
  echo "Usage: $0 /path/to/host-oracle" >&2
  exit 2
fi
command -v "$CC" >/dev/null 2>&1 || {
  echo "IA-16 GCC is required: $CC" >&2
  exit 2
}

COMMON=(
  -Isrc -std=gnu11 -Os -march=i8086 -mcmodel=tiny -mmsdos
  -fno-jump-tables -fno-inline-small-functions -fomit-frame-pointer
  -fno-ident -fno-stack-protector -fno-pic -fno-pie
  -ffreestanding -fno-builtin -ffunction-sections -fdata-sections
  -DMINI_SHOGI_DOS16
  -DMINI_SHOGI_MAILBOX -DMINI_SHOGI_MAILBOX_SHARED_DIRS
  -DMINI_SHOGI_NO_MOVE_NUMBER -DMINI_SHOGI_PACKED_MOVE
  -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_SHARE_MOVE_SEARCH
  -DMINI_SHOGI_ASSUME_MOVE_CAPACITY -DMINI_SHOGI_TRUST_GENERATED_DROPS
  -DMINI_SHOGI_TRUST_TERMINAL_INPUTS
  -DSHOGI_MAX_BOARD_MOVES=308 -DSHOGI_MAX_DROP_MOVES=523 -DSHOGI_MAX_MOVES=523
)
LINK=(
  -nostdlib -static -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none
)
SOURCES=(
  terminal/tiny_terminal.c terminal/start-dos16.S
  src/position.c src/movegen.c
)
BEST=999999
BEST_NAME=
BEST_RAW=
printf 'Compiler: %s\n' "$("$CC" --version | head -n 1)"
printf 'Target: 8086 real-mode DOS tiny-model COM; each release profile has an instrumented parity-test twin.\n\n'

build_one() {
  local name=$1
  shift
  local raw="$OUT_DIR/$name.COM"
  local test="$OUT_DIR/$name-TEST.COM"
  local log="$OUT_DIR/$name.log"
  local tlog="$OUT_DIR/$name-test.log"
  local bytes hash

  if ! "$CC" "${COMMON[@]}" "$@" "${LINK[@]}" "${SOURCES[@]}" -o "$raw" >"$log" 2>&1; then
    printf 'BUILD_FAILED %-36s\n' "$name"
    cat "$log"
    return 0
  fi
  bytes=$(wc -c < "$raw" | tr -d ' ')
  if [ "$bytes" -le 0 ] || [ "$bytes" -ge 65536 ]; then
    printf 'BAD_COM_SIZE %-36s %s\n' "$name" "$bytes"
    return 0
  fi

  if ! "$CC" "${COMMON[@]}" "$@" -DMINI_SHOGI_DOS_TEST_IO \
       "${LINK[@]}" "${SOURCES[@]}" -o "$test" >"$tlog" 2>&1; then
    printf 'TEST_IMAGE_BUILD_FAILED %-25s\n' "$name"
    cat "$tlog"
    return 0
  fi
  if ! python3 terminal/test-dos16.py "$test" "$HOST" >>"$tlog" 2>&1; then
    printf 'PARITY_FAILED %-34s %s bytes\n' "$name" "$bytes"
    cat "$tlog"
    return 0
  fi

  hash=$(sha256sum "$raw" | awk '{print $1}')
  printf '%-36s %6s bytes  %s\n' "$name" "$bytes" "$hash"
  if [ "$bytes" -lt "$BEST" ]; then
    BEST=$bytes
    BEST_NAME=$name
    BEST_RAW=$raw
  fi
}

build_one gcc-Os-baseline
build_one gcc-Os-rtd -mrtd
build_one gcc-Os-regparmcall -mregparmcall
build_one gcc-Os-rtd-regparmcall -mrtd -mregparmcall
build_one gcc-Os-short-jumps -mshort-jumps
build_one gcc-Os-flto -flto
build_one gcc-Os-flto-rtd -flto -mrtd
build_one gcc-Os-flto-regparmcall -flto -mregparmcall
build_one gcc-Os-flto-rtd-regparmcall -flto -mrtd -mregparmcall
build_one gcc-Os-inline-small -finline-small-functions
build_one gcc-O2 -O2
build_one gcc-O2-rtd -O2 -mrtd
build_one gcc-Os-rtd-no-ds -mrtd -mno-callee-assume-ds-data-segment
build_one gcc-Os-regparm-no-ds -mregparmcall -mno-callee-assume-ds-data-segment
build_one gcc-Os-regparm-no-ss -mregparmcall -mno-callee-assume-ss-data-segment
build_one gcc-Os-regparm-no-ds-no-ss -mregparmcall -mno-callee-assume-ds-data-segment -mno-callee-assume-ss-data-segment
build_one gcc-Os-rtd-no-ds-no-ss -mrtd -mno-callee-assume-ds-data-segment -mno-callee-assume-ss-data-segment
build_one gcc-Os-regparm-callused-si -mregparmcall -fcall-used-si
build_one gcc-Os-regparm-callused-di -mregparmcall -fcall-used-di
build_one gcc-Os-regparm-callused-si-di -mregparmcall -fcall-used-si -fcall-used-di
build_one gcc-Os-regparm-callused-si-di-bp -mregparmcall -fcall-used-si -fcall-used-di -fcall-used-bp

build_one gcc-Os-regparm-fast-glyph -mregparmcall -DMINI_SHOGI_FAST_GLYPH
build_one gcc-Os-regparm-fast-square -mregparmcall -DMINI_SHOGI_FAST_SQUARE
build_one gcc-Os-regparm-fast-glyph-square -mregparmcall -DMINI_SHOGI_FAST_GLYPH -DMINI_SHOGI_FAST_SQUARE
build_one gcc-Os-regparm-fast-glyph-rep -mregparmcall -DMINI_SHOGI_FAST_GLYPH -DMINI_SHOGI_REP_STRING_ROUTINES
build_one gcc-Os-regparm-inplace-drop -mregparmcall -DMINI_SHOGI_INPLACE_DROP
build_one gcc-Os-regparm-fast-glyph-inplace-drop -mregparmcall -DMINI_SHOGI_FAST_GLYPH -DMINI_SHOGI_INPLACE_DROP
build_one gcc-Os-regparm-fast-glyph-batch-board -mregparmcall -DMINI_SHOGI_FAST_GLYPH -DMINI_SHOGI_BATCH_BOARD_OUTPUT
build_one gcc-Os-regparm-inline-small -mregparmcall -finline-small-functions
build_one gcc-Os-regparm-inline-functions -mregparmcall -finline-functions
build_one gcc-Os-regparm-pack-struct -mregparmcall -fpack-struct=1
build_one gcc-Os-regparm-short-enums -mregparmcall -fshort-enums
build_one gcc-Os-regparm-fast-glyph-pack-struct -mregparmcall -DMINI_SHOGI_FAST_GLYPH -fpack-struct=1
if [ -z "$BEST_RAW" ]; then
  echo "No DOS COM candidate passed build and DOSBox parity." >&2
  exit 1
fi
cp "$BEST_RAW" "$OUT_DIR/mini-shogi-dos16-best.COM"
printf '\nBEST: %s (%s bytes)\n' "$BEST_NAME" "$BEST"
sha256sum "$OUT_DIR/mini-shogi-dos16-best.COM"
file "$OUT_DIR/mini-shogi-dos16-best.COM"
