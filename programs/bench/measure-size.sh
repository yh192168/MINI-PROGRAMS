#!/bin/sh
set -eu

ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
CC=${CC:-cc}
CFLAGS=${CFLAGS:--std=c11 -Os -flto -ffunction-sections -fdata-sections -fno-ident -fno-stack-protector -fno-pie -fno-unwind-tables -fno-asynchronous-unwind-tables -fomit-frame-pointer}
LDFLAGS=${LDFLAGS:--no-pie -Wl,--gc-sections -Wl,--build-id=none -s}
OUT_DIR=${OUT_DIR:-"$ROOT/build/size"}
mkdir -p "$OUT_DIR"

# Deliberate word splitting permits callers to override compiler flags.
# shellcheck disable=SC2086
$CC $CFLAGS "$ROOT/othello/tiny/main.c" $LDFLAGS -o "$OUT_DIR/othello-tiny"
# shellcheck disable=SC2086
$CC $CFLAGS "$ROOT/chess/reference/chess.c" "$ROOT/chess/reference/main.c" $LDFLAGS -o "$OUT_DIR/chess-legal-opponent"
# shellcheck disable=SC2086
$CC $CFLAGS "$ROOT/computer-game/pong/reference/pong.c" "$ROOT/computer-game/pong/reference/main.c" $LDFLAGS -o "$OUT_DIR/pong-terminal"

if command -v sha256sum >/dev/null 2>&1; then
    HASH='sha256sum'
else
    HASH='shasum -a 256'
fi

printf 'profile\tbytes\tsha256\tartifact\n' > "$OUT_DIR/sizes.tsv"
for item in \
    "othello-tiny:$OUT_DIR/othello-tiny" \
    "chess-legal-opponent:$OUT_DIR/chess-legal-opponent" \
    "pong-terminal:$OUT_DIR/pong-terminal"
do
    name=${item%%:*}
    path=${item#*:}
    bytes=$(wc -c < "$path" | tr -d '[:space:]')
    hash=$($HASH "$path" | awk '{print $1}')
    printf '%s\t%s\t%s\t%s\n' "$name" "$bytes" "$hash" "$path" >> "$OUT_DIR/sizes.tsv"
done

{
    printf 'compiler: '
    $CC --version | head -n 1
    printf 'CFLAGS: %s\n' "$CFLAGS"
    printf 'LDFLAGS: %s\n' "$LDFLAGS"
    printf 'target: '
    uname -sm
    printf '\n'
    cat "$OUT_DIR/sizes.tsv"
} > "$OUT_DIR/measurement.txt"

cat "$OUT_DIR/measurement.txt"
