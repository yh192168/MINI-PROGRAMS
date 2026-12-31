#!/usr/bin/env python3
"""Z80 single-source selector with zero-empty board encoding using the kosarev/z80 emulator."""
from pathlib import Path
import hashlib
import random
import sys

from z80 import Asm, SourceFile, Z80Machine
from shogi_move_oracle import BACK, empty_board, expected_moves, start_position

ORG = 0x8000
RETURN = 0x0200
BOARD_BASE = 0x2000
BOARD = BOARD_BASE + 1
BOARD_BYTES = 130
SENTINEL = 0x0f

TABLES = {
    1: ("vectors_common", 3, 1),  # Pawn and Lance share -10.
    2: ("vectors_common", 3, 1),
    3: ("vectors_common", 4, 2),
    4: ("vectors_common", 3, 5),  # Silver: -10,-11,-9,+9,+11.
    5: ("vectors_common", 0, 6),  # Gold: orthogonals + forward diagonals.
    6: ("vectors_common", 4, 4),  # Bishop's four adjacent diagonals.
    7: ("vectors_common", 0, 4),  # Rook's four orthogonals.
    8: ("vectors_common", 0, 8),  # King: all adjacent directions.
}



def compact_board(board: bytearray) -> bytearray:
    result = bytearray(board)
    for index, value in enumerate(result):
        if value == SENTINEL:
            result[index] = 0xff
        elif value == 0 or value & 0x80:
            result[index] = 0x00
        else:
            result[index] = value
    return result


def assemble(path: str):
    source = SourceFile(path)
    code = Asm().assemble(source)
    code.resolve()
    blocks = code.encode()
    if len(blocks) != 1:
        raise AssertionError(f"expected one binary block, got {len(blocks)}")
    addr, image = blocks[0]
    if len(image) != 18:
        raise AssertionError(
            f"unexpected Z80 image size: {len(image)} bytes (expected 18)")
    Path("build").mkdir(exist_ok=True)
    Path("build/shogi-z80-single-source-v2.bin").write_bytes(image)
    digest = hashlib.sha256(image).hexdigest()
    print(f"Z80 image: {len(image)} bytes; SHA-256 {digest}")
    tables = {
        kind: (code.get_symbol(symbol).evaluate() + offset, count)
        for kind, (symbol, offset, count) in TABLES.items()
    }
    return addr, image, tables


def execute(image: bytes, addr: int, table: int, count: int,
            board: bytearray, source: int, bias: int = 0):
    if addr < BOARD_BASE + 1 + BOARD_BYTES and BOARD_BASE < addr + len(image):
        raise AssertionError("Z80 program overlaps board workspace")
    machine = Z80Machine()
    machine.set_memory_block(addr, image)
    machine.set_memory_block(BOARD_BASE, b"\xff" + bytes(compact_board(board)))
    machine.set_memory_block(RETURN, b"\x76")  # HALT after RET
    machine.set_memory_block(0xfffe, RETURN.to_bytes(2, "little"))

    source_address = BOARD + source
    machine.hl = source_address
    machine.c = (source_address - bias) & 0xff
    machine.de = table
    machine.b = count
    machine.sp = 0xfffe
    machine.f = 0
    machine.pc = addr
    machine.ticks_to_stop = 100_000
    machine.run()
    if not machine.halted:
        raise AssertionError("Z80 routine did not return to HALT")
    return machine.hl, machine.b, machine.f


def check(path_data, board: bytearray, source: int, label: str):
    addr, image, tables = path_data
    kind = board[source]
    if kind not in range(1, 9):
        raise AssertionError(f"{label}: source must be a Black piece")
    table, count = tables[kind]
    result_hl, remaining, flags = execute(
        image, addr, table, count, board, source,
        10 if kind == 3 else 0)
    expected = [
        dst for src, dst in expected_moves(board, 0)
        if src == source
    ]
    found = bool(flags & 0x40)
    if not expected:
        if found or remaining != 0:
            raise AssertionError(
                f"{label}: expected no move (Z=0,B=0), "
                f"got Z={int(found)}, B={remaining}")
        return
    if not found or remaining == 0:
        raise AssertionError(
            f"{label}: expected a move (Z=1,B>0), "
            f"got Z={int(found)}, B={remaining}")
    target = result_hl - BOARD
    if target not in expected:
        raise AssertionError(
            f"{label}: target {target} not in oracle list {expected}")
    value = board[target]
    if value not in (0, 0x80) and not (0x81 <= value <= 0x88):
        raise AssertionError(f"{label}: target is blocked ({value:#x})")


def main(path: str):
    path_data = assemble(path)
    cases = 0

    board = start_position()
    check(path_data, board, 80, "start-pawn")
    cases += 1
    check(path_data, board, 100, "start-lance")
    cases += 1

    for kind in range(1, 9):
        board = empty_board()
        source = 6 * 10 + 5
        board[source] = kind
        check(path_data, board, source, f"piece-kind-{kind}")
        cases += 1

    board = empty_board()
    source = 6 * 10 + 5
    board[source] = 3  # Knight
    for delta in (-11, -10, -9, -1, 1, 9, 10, 11, -21, -19):
        board[source + delta] = 1
    check(path_data, board, source, "all-targets-blocked")
    cases += 1

    for kind in range(1, 9):
        for col in (0, 8):
            board = empty_board()
            source = 4 * 10 + col
            board[source] = kind
            check(path_data, board, source, f"edge-{kind}-{col}")
            cases += 1

    for col in (0, 8):
        board = empty_board()
        source = 2 * 10 + col
        board[source] = 3
        check(path_data, board, source, f"knight-top-corner-{col}")
        cases += 1

    rng = random.Random(0x80B)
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
        check(path_data, board, source, f"random-{index}")
        cases += 1

    print(f"Z80 zero-empty selector passed: {len(path_data[1])} bytes; {cases} oracle cases.")


if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: z80_single_source_v2_test.py SOURCE.asm")
    main(sys.argv[1])
