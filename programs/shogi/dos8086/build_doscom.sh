#!/bin/sh
set -eu

ROOT=$(CDPATH= cd -- "$(dirname "$0")/../../.." && pwd)
DOSMC_DIR=${DOSMC_DIR:-$ROOT/build/dosmc}
OUT_DIR=${OUT_DIR:-$ROOT/build/doscom}
mkdir -p "$OUT_DIR"

if [ ! -x "$DOSMC_DIR/dosmc" ]; then
    mkdir -p "$(dirname "$DOSMC_DIR")"
    git clone --depth 1 https://github.com/pts/dosmc "$DOSMC_DIR"
fi

(
    cd "$DOSMC_DIR"
    ./dosmc --prepare
    ./dosmc -mt -os -zastd=c99 \
      -i="$ROOT/programs/shogi/src" \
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
