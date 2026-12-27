#!/bin/sh
set -eu

ROOT=$(CDPATH= cd -- "$(dirname "$0")/../../.." && pwd)
DOSMC_DIR=${DOSMC_DIR:-$ROOT/build/dosmc}
OUT_DIR=${OUT_DIR:-$ROOT/build/doscom}
DOSMC_REF=${DOSMC_REF:-7376777095cb731239b83a9bc59d70468057f5f5}
mkdir -p "$OUT_DIR"

if [ ! -x "$DOSMC_DIR/dosmc" ]; then
    mkdir -p "$(dirname "$DOSMC_DIR")"
    git init "$DOSMC_DIR"
    git -C "$DOSMC_DIR" remote add origin https://github.com/pts/dosmc
    git -C "$DOSMC_DIR" fetch --depth 1 origin "$DOSMC_REF"
    git -C "$DOSMC_DIR" checkout --detach FETCH_HEAD
fi

(
    cd "$DOSMC_DIR"
    ./dosmc --prepare
    ./dosmc -mt -os -zastd=c99 \
      -i="$ROOT/programs/shogi/src" \
      -DMINI_SHOGI_DOSMC \
      -DMINI_SHOGI_NO_MOVE_NUMBER \
      -DMINI_SHOGI_FIRST_LEGAL_ACTION \
      -DMINI_SHOGI_TRUST_GENERATED_MOVES \
      -DMINI_SHOGI_ZERO_INIT_POSITION \
      -DSHOGI_MAX_MOVES=523 \
      -fe="$OUT_DIR/mini-shogi.com" \
      "$ROOT/programs/shogi/dos8086/tiny_dos.c" \
      "$ROOT/programs/shogi/src/position.c" \
      "$ROOT/programs/shogi/src/movegen.c"
)

test -s "$OUT_DIR/mini-shogi.com"
printf 'DOS COM bytes: '
wc -c < "$OUT_DIR/mini-shogi.com"
sha256sum "$OUT_DIR/mini-shogi.com"
