#!/usr/bin/env python3
"""6502 single-source Shogi selector differential tests."""
from pathlib import Path
import hashlib
import random
import subprocess
import sys

from py65.devices.mpu6502 import MPU
from shogi_move_oracle import empty_board, expected_moves, start_position, SENTINEL

LOAD = 0x8000
CALLER = 0x0200
RETURN = CALLER + 3
BOARD_PAGE = 0x2000
BOARD = BOARD_PAGE + 1
VECTOR_COMMON_OFFSET = 15
TABLES = {
    1: (3, 1),  # Pawn
    2: (3, 1),  # Lance
    3: (4, 2),  # Knight reuses -11/-9 with source offset pre-biased by -10.
    4: (3, 5),  # Silver
    5: (0, 6),  # Gold
    6: (4, 4),  # Bishop
    7: (0, 4),  # Rook
    8: (0, 8),  # King
}


def compact_board(board: bytearray) -> bytearray:
    result = bytearray(board)
    for index, value in enumerate(result):
        if value == SENTINEL:
            result[index] = 0xff
        elif value == 0 or value & 0x80:
            result[index] = 0
        else:
            result[index] = value
    return result


def assemble(source_path: str, config_path: str) -> bytes:
    build = Path("build")
    build.mkdir(exist_ok=True)
    obj = build / "shogi6502.o"
    image_path = build / "shogi6502.bin"
    subprocess.run(["ca65", source_path, "-o", str(obj)], check=True)
    subprocess.run(
        ["ld65", "-C", config_path, str(obj), "-o", str(image_path)],
        check=True,
    )
    image = image_path.read_bytes()
    if len(image) != 23:
        raise AssertionError(f"expected 23-byte 6502 image, got {len(image)}")
    digest = hashlib.sha256(image).hexdigest()
    print(f"6502 image: {len(image)} bytes; SHA-256 {digest}")
    return image


def execute(image: bytes, board: bytearray, source: int, kind: int):
    memory = [0] * 0x10000
    memory[LOAD:LOAD + len(image)] = image
    memory[BOARD_PAGE] = 0xff
    compact = compact_board(board)
    memory[BOARD:BOARD + len(compact)] = compact

    table_offset, count = TABLES[kind]
    table = LOAD + VECTOR_COMMON_OFFSET + table_offset
    memory[0x00] = table & 0xff
    memory[0x01] = (table >> 8) & 0xff
    memory[0x02] = (source + 1 - (10 if kind == 3 else 0)) & 0xff

    # Execute a real JSR/RTS pair to test the subroutine calling convention.
    memory[CALLER:CALLER + 4] = [
        0x20, LOAD & 0xff, (LOAD >> 8) & 0xff, 0x00
    ]
    mpu = MPU(memory=memory)
    mpu.pc = CALLER
    mpu.sp = 0xff
    mpu.y = count - 1
    mpu.p = 0x21  # Start with carry set; the loop's CLC owns carry normalization.
    for _ in range(1000):
        if mpu.pc == RETURN:
            break
        mpu.step()
    else:
        raise AssertionError("6502 selector failed to return")
    return mpu.x, mpu.p & 0x80


def check(image: bytes, board: bytearray, source: int, label: str):
    kind = board[source]
    if kind not in range(1, 9):
        raise AssertionError(f"{label}: source must be a Black piece")
    target, status = execute(image, board, source, kind)
    expected = [
        dst for src, dst in expected_moves(board, 0)
        if src == source
    ]
    if not expected:
        if status != 0x80:
            raise AssertionError(f"{label}: expected N=1 for no move, got N={int(bool(status))}")
        return
    if status != 0:
        raise AssertionError(f"{label}: expected N=0 for a found move, got N={int(bool(carry))}")
    # X is an offset from the page-aligned $2000 base; the mailbox starts at
    # $2001, so convert it back to the oracle's board-relative square index.
    target_square = (target - 1) & 0xff
    if target_square not in expected:
        raise AssertionError(f"{label}: target {target_square} not in oracle list {expected}")


def main(source_path: str, config_path: str):
    image = assemble(source_path, config_path)
    cases = 0

    board = start_position()
    check(image, board, 80, "start-pawn")
    cases += 1
    check(image, board, 100, "start-lance")
    cases += 1

    for kind in range(1, 9):
        board = empty_board()
        source = 6 * 10 + 5
        board[source] = kind
        check(image, board, source, f"piece-kind-{kind}")
        cases += 1

    board = empty_board()
    source = 6 * 10 + 5
    board[source] = 3
    for delta in (-11, -10, -9, -1, 1, 9, 10, 11, -21, -19):
        board[source + delta] = 1
    check(image, board, source, "all-targets-blocked")
    cases += 1

    for kind in range(1, 9):
        for col in (0, 8):
            board = empty_board()
            source = 4 * 10 + col
            board[source] = kind
            check(image, board, source, f"edge-{kind}-{col}")
            cases += 1

    for col in (0, 8):
        board = empty_board()
        source = 2 * 10 + col
        board[source] = 3
        check(image, board, source, f"knight-top-corner-{col}")
        cases += 1

    rng = random.Random(0x6502)
    for index in range(60):
        board = empty_board()
        row = rng.randrange(3, 10)
        col = rng.randrange(1, 8)
        source = row * 10 + col
        kind = rng.randrange(1, 9)
        board[source] = kind
        for _ in range(rng.randrange(1, 30)):
            r = rng.randrange(2, 11)
            c = rng.randrange(0, 9)
            pos = r * 10 + c
            if pos == source:
                continue
            other = rng.randrange(1, 9)
            side = rng.randrange(2)
            board[pos] = other | (0x80 if side else 0)
        check(image, board, source, f"random-{index}")
        cases += 1

    print(f"6502 selector passed: {len(image)} bytes; {cases} oracle cases.")


if __name__ == "__main__":
    if len(sys.argv) != 3:
        raise SystemExit("usage: mos6502_single_source_test.py SOURCE.s CONFIG.cfg")
    main(sys.argv[1], sys.argv[2])
