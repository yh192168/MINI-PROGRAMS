#!/bin/sh
set -eu
CC=${CC:-cc}

tmp=${TMPDIR:-/tmp}/shogi-mailbox-diff-$$
mkdir -p "$tmp"
trap 'rm -rf "$tmp"' EXIT HUP INT TERM

common="-std=c11 -O2 -Wall -Wextra -Wpedantic -Isrc -DSHOGI_MAX_MOVES=523 -DMINI_SHOGI_PACKED_MOVE"

# Independent coordinate/rank reference generator and rule engine.
$CC $common \
  -Dgenerate_pseudo_legal=generate_pseudo_legal_ref \
  -Dgenerate_pseudo_legal_drops=generate_pseudo_legal_drops_ref \
  -c src/movegen.c -o "$tmp/ref.o"
$CC $common \
  -Dgenerate_pseudo_legal=generate_pseudo_legal_ref \
  -Dgenerate_pseudo_legal_drops=generate_pseudo_legal_drops_ref \
  -c src/position.c -o "$tmp/position.o"

build_variant()
{
    name=$1
    width=$2
    shift 2
    if [ "$width" = 10 ]; then
        width_flag="-DMINI_SHOGI_MAILBOX10"
    else
        width_flag=""
    fi
    $CC $common -DMINI_SHOGI_MAILBOX $width_flag \
      -DMINI_SHOGI_MAILBOX_SHARED_DIRS -DMINI_SHOGI_MAILBOX_BULK_INIT \
      "$@" \
      -Dgenerate_pseudo_legal=generate_pseudo_legal_mailbox10 \
      -c src/movegen.c -o "$tmp/$name.o"
    $CC $common tests/mailbox10_differential.c \
      "$tmp/ref.o" "$tmp/$name.o" "$tmp/position.o" -o "$tmp/$name"
    "$tmp/$name"
}

# Same oracle and deterministic legal-game walk for every width/encoding.
for width in 10 11; do
    build_variant mailbox${width}-switch "$width"
    build_variant mailbox${width}-table "$width" -DMINI_SHOGI_MAILBOX_TABLE
    build_variant mailbox${width}-table-all "$width" -DMINI_SHOGI_MAILBOX_TABLE_ALL
    build_variant mailbox${width}-table-signed "$width" -DMINI_SHOGI_MAILBOX_TABLE_SIGNED
done
