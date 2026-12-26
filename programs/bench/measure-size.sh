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
CHESS_CFLAGS=${CHESS_CFLAGS:--std=c11 -Oz -flto -fno-inline-small-functions -DCHESS_TINY_PROFILE -ffreestanding -fno-builtin -fno-ident -fno-stack-protector -fno-pie -fno-unwind-tables -fno-asynchronous-unwind-tables -fomit-frame-pointer -fno-jump-tables -fvisibility=hidden -ffunction-sections -fdata-sections}
# shellcheck disable=SC2086
$CC $CHESS_CFLAGS -nostdlib -static -no-pie -Wl,-e,_start \
    -Wl,--gc-sections -Wl,--build-id=none \
    -Wl,-T,"$ROOT/othello/tiny/elf-x86_64.ld" -s \
    "$ROOT/chess/reference/chess.c" "$ROOT/chess/tiny/linux_x86_64.c" -o "$OUT_DIR/chess-linux-x86_64"
python3 "$ROOT/othello/tiny/minimize_elf.py" "$OUT_DIR/chess-linux-x86_64"
PONG_CFLAGS=${PONG_CFLAGS:--std=c11 -Oz -flto -fno-inline-small-functions -fno-jump-tables -mno-sse -mno-sse2 -mno-mmx -DPONG_SINGLE_WRITE -DPONG_COMPACT_SCORE -DPONG_TINY_STATE -DPONG_TINY_PROFILE -fomit-frame-pointer -ffreestanding -fno-builtin -fno-ident -fno-stack-protector -fno-pie -fno-unwind-tables -fno-asynchronous-unwind-tables -ffunction-sections -fdata-sections}
# shellcheck disable=SC2086
$CC $PONG_CFLAGS -nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none \
    -Wl,-T,"$ROOT/othello/tiny/elf-x86_64.ld" -s \
    "$ROOT/computer-game/pong/reference/pong.c" "$ROOT/computer-game/pong/tiny/linux_x86_64.c" -o "$OUT_DIR/pong-linux-x86_64"
python3 "$ROOT/othello/tiny/minimize_elf.py" "$OUT_DIR/pong-linux-x86_64"
TETRIS_CFLAGS=${TETRIS_CFLAGS:--std=c11 -Oz -flto -fno-inline-small-functions -mno-sse -mno-sse2 -mno-mmx -DTETRIS_TINY_PROFILE -DTETRIS_PACKED_BOARD -fomit-frame-pointer -ffreestanding -fno-builtin -fno-ident -fno-stack-protector -fno-pie -fno-unwind-tables -fno-asynchronous-unwind-tables -ffunction-sections -fdata-sections}
# shellcheck disable=SC2086
$CC $TETRIS_CFLAGS -nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,"$ROOT/othello/tiny/elf-x86_64.ld" -s "$ROOT/computer-game/tetris/reference/tetris.c" "$ROOT/computer-game/tetris/tiny/linux_x86_64.c" -o "$OUT_DIR/tetris-linux-x86_64"
    "$ROOT/computer-game/tetris/reference/tetris.c" "$ROOT/computer-game/tetris/tiny/linux_x86_64.c" -o "$OUT_DIR/tetris-linux-x86_64"
python3 "$ROOT/othello/tiny/minimize_elf.py" "$OUT_DIR/tetris-linux-x86_64"

# Pong's selected profile uses compact state/single-write and disables SSE-family codegen; Tetris also uses its tiny behavior profile. Both are full ELF sizes after section-metadata removal.
CALC_CFLAGS=${CALC_CFLAGS:--std=c11 -Oz -flto -ffreestanding -fno-builtin -fno-ident -fno-stack-protector -fno-pie -fno-unwind-tables -fno-asynchronous-unwind-tables -fomit-frame-pointer}
# shellcheck disable=SC2086
$CC $CALC_CFLAGS -nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections \
    -Wl,--build-id=none -Wl,-T,"$ROOT/othello/tiny/elf-x86_64.ld" -s \
    "$ROOT/calculator/tiny/linux_x86_64.c" -o "$OUT_DIR/calculator-linux-x86_64"
GAME_CFLAGS=${GAME_CFLAGS:--std=c11 -Oz -flto -fno-inline-small-functions -ffreestanding -fno-builtin -fno-ident -fno-stack-protector -fno-pie -fno-unwind-tables -fno-asynchronous-unwind-tables -fomit-frame-pointer -ffunction-sections -fdata-sections}
# shellcheck disable=SC2086
$CC $GAME_CFLAGS -nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,"$ROOT/othello/tiny/elf-x86_64.ld" -s "$ROOT/tic-tac-toe/reference/tic_tac_toe.c" "$ROOT/tic-tac-toe/tiny/linux_x86_64.c" -o "$OUT_DIR/tic-tac-toe-linux-x86_64"
# shellcheck disable=SC2086
$CC $GAME_CFLAGS -nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,"$ROOT/othello/tiny/elf-x86_64.ld" -s "$ROOT/nim/reference/nim.c" "$ROOT/nim/tiny/linux_x86_64.c" -o "$OUT_DIR/nim-linux-x86_64"
# shellcheck disable=SC2086
$CC $GAME_CFLAGS -nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,"$ROOT/othello/tiny/elf-x86_64.ld" -s "$ROOT/connect-four/reference/connect_four.c" "$ROOT/connect-four/tiny/linux_x86_64.c" -o "$OUT_DIR/connect-four-linux-x86_64"
# shellcheck disable=SC2086
$CC $GAME_CFLAGS -nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,"$ROOT/othello/tiny/elf-x86_64.ld" -s "$ROOT/life/reference/life.c" "$ROOT/life/experiments/single_io_main.c" -o "$OUT_DIR/life-linux-x86_64"
# Keep the partial-I/O tolerant version beside the smaller single-I/O candidate.
# shellcheck disable=SC2086
$CC $GAME_CFLAGS -nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,"$ROOT/othello/tiny/elf-x86_64.ld" -s "$ROOT/life/reference/life.c" "$ROOT/life/tiny/linux_x86_64.c" -o "$OUT_DIR/life-stream-linux-x86_64"
# shellcheck disable=SC2086
# Maze is 563 B with -Oz -flto; disabling small-function inlining increases it by one byte.
MAZE_CFLAGS=$(printf '%s\n' "$GAME_CFLAGS" | sed 's/ -fno-inline-small-functions//')
# shellcheck disable=SC2086
$CC $MAZE_CFLAGS -nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,"$ROOT/othello/tiny/elf-x86_64.ld" -s "$ROOT/maze/reference/maze.c" "$ROOT/maze/tiny/linux_x86_64.c" -o "$OUT_DIR/maze-linux-x86_64"
# shellcheck disable=SC2086
$CC $GAME_CFLAGS -nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,"$ROOT/othello/tiny/elf-x86_64.ld" -s "$ROOT/typing-game/reference/typing.c" "$ROOT/typing-game/experiments/short_io_main.c" -o "$OUT_DIR/typing-game-linux-x86_64"
# Keep the partial-I/O tolerant typing frontend as a second candidate.
# shellcheck disable=SC2086
$CC $GAME_CFLAGS -nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,"$ROOT/othello/tiny/elf-x86_64.ld" -s "$ROOT/typing-game/reference/typing.c" "$ROOT/typing-game/tiny/linux_x86_64.c" -o "$OUT_DIR/typing-game-stream-linux-x86_64"
# shellcheck disable=SC2086
$CC $GAME_CFLAGS -DSUDOKU_FIRST_EMPTY -nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,"$ROOT/othello/tiny/elf-x86_64.ld" -s "$ROOT/sudoku/reference/sudoku.c" "$ROOT/sudoku/tiny/linux_x86_64.c" -o "$OUT_DIR/sudoku-linux-x86_64"
$CC $GAME_CFLAGS -nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,"$ROOT/othello/tiny/elf-x86_64.ld" -s "$ROOT/sudoku/reference/sudoku.c" "$ROOT/sudoku/tiny/linux_x86_64.c" -o "$OUT_DIR/sudoku-mrv-linux-x86_64"
$CC $GAME_CFLAGS -nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,"$ROOT/othello/tiny/elf-x86_64.ld" -s "$ROOT/password-generator/reference/password.c" "$ROOT/password-generator/tiny/linux_x86_64.c" -o "$OUT_DIR/password-generator-linux-x86_64"
$CC $GAME_CFLAGS -nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,"$ROOT/othello/tiny/elf-x86_64.ld" -s "$ROOT/file-compressor/reference/rle.c" "$ROOT/file-compressor/tiny/linux_x86_64.c" -o "$OUT_DIR/file-compressor-linux-x86_64"
$CC $GAME_CFLAGS -nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,"$ROOT/othello/tiny/elf-x86_64.ld" -s "$ROOT/web-server/reference/http_server.c" "$ROOT/web-server/tiny/linux_x86_64.c" -o "$OUT_DIR/web-server-linux-x86_64"
python3 "$ROOT/othello/tiny/minimize_elf.py" "$OUT_DIR/tic-tac-toe-linux-x86_64"
python3 "$ROOT/othello/tiny/minimize_elf.py" "$OUT_DIR/nim-linux-x86_64"
python3 "$ROOT/othello/tiny/minimize_elf.py" "$OUT_DIR/connect-four-linux-x86_64"
python3 "$ROOT/othello/tiny/minimize_elf.py" "$OUT_DIR/life-linux-x86_64"
python3 "$ROOT/othello/tiny/minimize_elf.py" "$OUT_DIR/life-stream-linux-x86_64"
python3 "$ROOT/othello/tiny/minimize_elf.py" "$OUT_DIR/maze-linux-x86_64"
python3 "$ROOT/othello/tiny/minimize_elf.py" "$OUT_DIR/typing-game-linux-x86_64"
python3 "$ROOT/othello/tiny/minimize_elf.py" "$OUT_DIR/typing-game-stream-linux-x86_64"
python3 "$ROOT/othello/tiny/minimize_elf.py" "$OUT_DIR/sudoku-linux-x86_64"
python3 "$ROOT/othello/tiny/minimize_elf.py" "$OUT_DIR/sudoku-mrv-linux-x86_64"
python3 "$ROOT/othello/tiny/minimize_elf.py" "$OUT_DIR/password-generator-linux-x86_64"
python3 "$ROOT/othello/tiny/minimize_elf.py" "$OUT_DIR/file-compressor-linux-x86_64"
python3 "$ROOT/othello/tiny/minimize_elf.py" "$OUT_DIR/web-server-linux-x86_64"
python3 "$ROOT/tic-tac-toe/tests/tiny_protocol_test.py" "$OUT_DIR/tic-tac-toe-linux-x86_64"
python3 "$ROOT/nim/tests/tiny_protocol_test.py" "$OUT_DIR/nim-linux-x86_64"
python3 "$ROOT/connect-four/tests/tiny_protocol_test.py" "$OUT_DIR/connect-four-linux-x86_64"
python3 "$ROOT/life/tests/tiny_protocol_test.py" "$OUT_DIR/life-linux-x86_64"
python3 "$ROOT/life/tests/tiny_protocol_test.py" "$OUT_DIR/life-stream-linux-x86_64"
python3 "$ROOT/maze/tests/tiny_protocol_test.py" "$OUT_DIR/maze-linux-x86_64"
python3 "$ROOT/typing-game/tests/tiny_protocol_test.py" "$OUT_DIR/typing-game-linux-x86_64"
python3 "$ROOT/typing-game/tests/tiny_protocol_test.py" "$OUT_DIR/typing-game-stream-linux-x86_64"
python3 "$ROOT/sudoku/tests/tiny_protocol_test.py" "$OUT_DIR/sudoku-linux-x86_64"
python3 "$ROOT/sudoku/tests/tiny_protocol_test.py" "$OUT_DIR/sudoku-mrv-linux-x86_64"
python3 "$ROOT/password-generator/tests/tiny_protocol_test.py" "$OUT_DIR/password-generator-linux-x86_64"
python3 "$ROOT/file-compressor/tests/tiny_protocol_test.py" "$OUT_DIR/file-compressor-linux-x86_64"
python3 "$ROOT/web-server/tests/tiny_protocol_test.py" "$OUT_DIR/web-server-linux-x86_64"
for candidate in "$OUT_DIR/tic-tac-toe-linux-x86_64" "$OUT_DIR/nim-linux-x86_64" "$OUT_DIR/connect-four-linux-x86_64" "$OUT_DIR/life-linux-x86_64" "$OUT_DIR/life-stream-linux-x86_64" "$OUT_DIR/maze-linux-x86_64" "$OUT_DIR/typing-game-linux-x86_64" "$OUT_DIR/typing-game-stream-linux-x86_64" "$OUT_DIR/sudoku-linux-x86_64" "$OUT_DIR/sudoku-mrv-linux-x86_64" "$OUT_DIR/password-generator-linux-x86_64" "$OUT_DIR/file-compressor-linux-x86_64" "$OUT_DIR/web-server-linux-x86_64"; do
    nm -u "$candidate" > "$candidate.undefined"
    test ! -s "$candidate.undefined"
done
# shellcheck disable=SC2086
$CC $CFLAGS "$ROOT/computer-game/pong/reference/pong.c" "$ROOT/computer-game/pong/reference/main.c" $LDFLAGS -o "$OUT_DIR/pong-terminal"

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
    "tetris-linux-x86_64:$OUT_DIR/tetris-linux-x86_64" \
    "calculator-linux-x86_64:$OUT_DIR/calculator-linux-x86_64" \
    "tic-tac-toe-linux-x86_64:$OUT_DIR/tic-tac-toe-linux-x86_64" \
    "nim-linux-x86_64:$OUT_DIR/nim-linux-x86_64" \
    "connect-four-linux-x86_64:$OUT_DIR/connect-four-linux-x86_64" \
    "life-linux-x86_64:$OUT_DIR/life-linux-x86_64" \
    "life-stream-linux-x86_64:$OUT_DIR/life-stream-linux-x86_64" \
    "maze-linux-x86_64:$OUT_DIR/maze-linux-x86_64" \
    "typing-game-linux-x86_64:$OUT_DIR/typing-game-linux-x86_64" \
    "typing-game-stream-linux-x86_64:$OUT_DIR/typing-game-stream-linux-x86_64" \
    "sudoku-linux-x86_64:$OUT_DIR/sudoku-linux-x86_64" \
    "sudoku-mrv-linux-x86_64:$OUT_DIR/sudoku-mrv-linux-x86_64" \
    "password-generator-linux-x86_64:$OUT_DIR/password-generator-linux-x86_64" \
    "file-compressor-linux-x86_64:$OUT_DIR/file-compressor-linux-x86_64" \
    "web-server-linux-x86_64:$OUT_DIR/web-server-linux-x86_64"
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
    printf '\nExecutable formats and load segments:\n'
    for path in "$OUT_DIR"/othello-* "$OUT_DIR"/chess-* "$OUT_DIR"/pong-* "$OUT_DIR"/tetris-* "$OUT_DIR"/tic-tac-toe-* "$OUT_DIR"/nim-* "$OUT_DIR"/connect-four-* "$OUT_DIR"/life-* "$OUT_DIR"/maze-* "$OUT_DIR"/typing-game-* "$OUT_DIR"/sudoku-* "$OUT_DIR"/password-generator-* "$OUT_DIR"/file-compressor-* "$OUT_DIR"/web-server-*; do
        file "$path"
        readelf -l "$path" 2>/dev/null | grep -E 'LOAD|INTERP' || true
    done
} > "$OUT_DIR/measurement.txt"

cat "$OUT_DIR/measurement.txt"
