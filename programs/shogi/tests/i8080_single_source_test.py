#!/usr/bin/env python3
"""Intel 8080 single-source vector selector, tested with an independent oracle."""
from pathlib import Path
import hashlib
import random
import subprocess
import sys

from z80 import I8080Machine
from shogi_move_oracle import empty_board, expected_moves, start_position, SENTINEL

LOAD = 0x0100
RETURN = 0x0200
BOARD_BASE = 0x2000
BOARD = BOARD_BASE + 1
BOARD_BYTES = 130
CODE_BYTES = 12

TABLES = {
    1: (3, 1),  # Pawn/Lance: shared forward offset.
    2: (3, 1),
    3: (4, 2),  # Knight shares -11/-9 with source low byte biased by -10.
    4: (3, 5),  # Silver.
    5: (0, 6),  # Gold.
    6: (4, 4),  # Bishop.
    7: (0, 4),  # Rook.
    8: (0, 8),  # King.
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


def assemble(source_path: str) -> bytes:
    output = Path("build/shogi-i8080-single-source.com")
    output.parent.mkdir(exist_ok=True)
    try:
        result = subprocess.run(
            ["asm80", "-o", str(output), source_path],
            check=True,
            capture_output=True,
            text=True,
        )
    except subprocess.CalledProcessError as exc:
        raise RuntimeError(
            "asm80 failed; stdout=" + repr(exc.stdout)
            + "; stderr=" + repr(exc.stderr)
        ) from exc
    if result.stdout:
        print(result.stdout)
    if result.stderr:
        print(result.stderr)
    image = output.read_bytes()
    if len(image) != 20:
        raise AssertionError(f"expected 20-byte 8080 image, got {len(image)}")
    digest = hashlib.sha256(image).hexdigest()
    print(f"8080 image: {len(image)} bytes; SHA-256 {digest}")
    return image


def execute(image: bytes, board: bytearray, source: int, kind: int):
    if len(image) >= BOARD_BASE - LOAD:
        raise AssertionError("8080 image overlaps board workspace")
    machine = I8080Machine()
    machine.set_memory_block(LOAD, image)
    machine.set_memory_block(BOARD_BASE, b"\xff" + bytes(compact_board(board)))
    machine.set_memory_block(RETURN, b"\x76")  # HLT after RET
    machine.set_memory_block(0xfffe, RETURN.to_bytes(2, "little"))

    source_address = BOARD + source
    table_offset, count = TABLES[kind]
    machine.hl = source_address
    machine.c = (source_address - (10 if kind == 3 else 0)) & 0xff
    machine.de = LOAD + CODE_BYTES + table_offset
    machine.b = count
    machine.sp = 0xfffe
    machine.f = 0
    machine.pc = LOAD
    machine.ticks_to_stop = 100_000
    machine.run()
    if machine.pc != RETURN + 1:
        raise AssertionError(
            f"8080 routine did not return to HLT: PC={machine.pc:04x}")
    return machine.hl, machine.b, machine.f


def check(image: bytes, board: bytearray, source: int, label: str):
    kind = board[source]
    if kind not in range(1, 9):
        raise AssertionError(f"{label}: source must be a Black piece")
    got_hl, remaining, flags = execute(image, board, source, kind)
    expected = [
        dst for src, dst in expected_moves(board, 0)
        if src == source
    ]
    found = bool(flags & 0x40)
    if not expected:
        if remaining != 0:
            raise AssertionError(
                f"{label}: expected no move (B=0), got B={remaining}")
        return
    if not found or remaining == 0:
        raise AssertionError(
            f"{label}: expected found move (Z=1,B>0), "
            f"got Z={int(found)}, B={remaining}")
    target = got_hl - BOARD
    if target not in expected:
        raise AssertionError(
            f"{label}: target {target} not in oracle list {expected}")
    value = board[target]
    if value not in (0, 0x80) and not (0x81 <= value <= 0x88):
        raise AssertionError(f"{label}: target is blocked ({value:#x})")


def main(source_path: str):
    image = assemble(source_path)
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

    rng = random.Random(0x8080)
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
            other_kind = rng.randrange(1, 9)
            side = rng.randrange(2)
            board[pos] = other_kind | (0x80 if side else 0)
        check(image, board, source, f"random-{index}")
        cases += 1

    print(f"8080 selector passed: {len(image)} bytes; {cases} oracle cases.")


if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: i8080_single_source_test.py SOURCE.asm")
    main(sys.argv[1])
