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
$CC $CFLAGS "$ROOT/othello/tiny/main.c" $LDFLAGS -o "$OUT_DIR/othello-tiny-libc"
# shellcheck disable=SC2086
$CC $CFLAGS -ffreestanding -fno-builtin -nostdlib -static -no-pie \
    -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none \
    -Wl,-T,"$ROOT/othello/tiny/elf-x86_64.ld" -s \
    "$ROOT/othello/tiny/linux_x86_64.c" -o "$OUT_DIR/othello-linux-x86_64"
# shellcheck disable=SC2086
$CC $CFLAGS "$ROOT/chess/reference/chess.c" "$ROOT/chess/reference/main.c" $LDFLAGS -o "$OUT_DIR/chess-legal-opponent"
# shellcheck disable=SC2086
$CC $CFLAGS -ffreestanding -fno-builtin -fno-jump-tables -fvisibility=hidden -nostdlib -static -no-pie \
    -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none \
    -Wl,-T,"$ROOT/othello/tiny/elf-x86_64.ld" -s \
    "$ROOT/chess/reference/chess.c" "$ROOT/chess/tiny/linux_x86_64.c" -o "$OUT_DIR/chess-linux-x86_64"
# shellcheck disable=SC2086
$CC $CFLAGS -ffreestanding -fno-builtin -fno-jump-tables -nostdlib -static -no-pie \
    -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none \
    -Wl,-T,"$ROOT/othello/tiny/elf-x86_64.ld" -s \
    "$ROOT/computer-game/pong/reference/pong.c" "$ROOT/computer-game/pong/tiny/linux_x86_64.c" -o "$OUT_DIR/pong-linux-x86_64"
# shellcheck disable=SC2086
$CC $CFLAGS "$ROOT/computer-game/pong/reference/pong.c" "$ROOT/computer-game/pong/reference/main.c" $LDFLAGS -o "$OUT_DIR/pong-terminal"
# shellcheck disable=SC2086
$CC $CFLAGS "$ROOT/computer-game/fps/reference/fps.c" "$ROOT/computer-game/fps/reference/main.c" $LDFLAGS -o "$OUT_DIR/fps-maze-terminal"
NASM=${NASM:-nasm}
$NASM -f bin "$ROOT/standalone-executable/tiny/linux_x86_64.asm" -o "$OUT_DIR/standalone-hello-y"
chmod +x "$OUT_DIR/standalone-hello-y"

if command -v sha256sum >/dev/null 2>&1; then
    HASH='sha256sum'
else
    HASH='shasum -a 256'
fi

printf 'profile\tbytes\tsha256\tartifact\n' > "$OUT_DIR/sizes.tsv"
for item in \
    "othello-tiny-libc:$OUT_DIR/othello-tiny-libc" \
    "othello-linux-x86_64:$OUT_DIR/othello-linux-x86_64" \
    "chess-legal-opponent:$OUT_DIR/chess-legal-opponent" \
    "chess-linux-x86_64:$OUT_DIR/chess-linux-x86_64" \
    "pong-terminal:$OUT_DIR/pong-terminal" \
    "pong-linux-x86_64:$OUT_DIR/pong-linux-x86_64" \
    "fps-maze-terminal:$OUT_DIR/fps-maze-terminal" \
    "standalone-hello-y:$OUT_DIR/standalone-hello-y"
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
    printf 'NASM: '
    $NASM -v
    printf '\n'
    cat "$OUT_DIR/sizes.tsv"
    printf '\nExecutable formats and load segments:\n'
    for path in "$OUT_DIR"/othello-* "$OUT_DIR"/chess-* "$OUT_DIR"/pong-* "$OUT_DIR"/fps-* "$OUT_DIR"/standalone-*; do
        file "$path"
        readelf -l "$path" 2>/dev/null | grep -E 'LOAD|INTERP' || true
    done
} > "$OUT_DIR/measurement.txt"

cat "$OUT_DIR/measurement.txt"
