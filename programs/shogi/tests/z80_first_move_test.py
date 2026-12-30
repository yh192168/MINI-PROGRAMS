#!/usr/bin/env python3
"""Z80 full-board first-candidate selector against an independent Shogi oracle."""
from pathlib import Path
import hashlib
import random
import sys

from z80 import Asm, SourceFile, Z80Machine
from shogi_move_oracle import empty_board, expected_moves, start_position, SENTINEL

ORG = 0x8000
RETURN = 0x0200
BOARD_BASE = 0x2000
BOARD_BYTES = 256

# Original Shogi kinds are compacted to the seven distinct adjacent-vector classes.
CLASS = {
    1: 1, 2: 1, 3: 2, 4: 3,
    5: 4, 6: 5, 7: 6, 8: 7,
    9: 4, 10: 4, 11: 4, 12: 4,
    13: 7, 14: 7,
}


def compact_page(board: bytearray) -> bytes:
    page = bytearray([0xff] * BOARD_BYTES)
    for index, value in enumerate(board):
        if value == SENTINEL:
            page[index] = 0xff
        elif value == 0 or value & 0x80:
            page[index] = 0
        else:
            page[index] = CLASS[value & 0x0f]
    return bytes(page)


def assemble(path: str):
    source = SourceFile(path)
    code = Asm().assemble(source)
    code.resolve()
    blocks = code.encode()
    if len(blocks) != 1:
        raise AssertionError(f"expected one binary block, got {len(blocks)}")
    addr, image = blocks[0]
    if addr != ORG:
        raise AssertionError(f"unexpected origin: {addr:#x}")
    if len(image) != 78:
        raise AssertionError(
            f"unexpected full-board Z80 size: {len(image)} bytes (expected 78)")
    Path("build").mkdir(exist_ok=True)
    Path("build/shogi-z80-first-move.bin").write_bytes(image)
    digest = hashlib.sha256(image).hexdigest()
    print(f"Z80 full-board image: {len(image)} bytes; SHA-256 {digest}")
    return addr, image


def execute(path_data, board: bytearray):
    addr, image = path_data
    machine = Z80Machine()
    machine.set_memory_block(addr, image)
    machine.set_memory_block(BOARD_BASE, compact_page(board))
    machine.set_memory_block(RETURN, b"\x76")  # HALT after RET
    machine.set_memory_block(0xfffe, RETURN.to_bytes(2, "little"))
    machine.sp = 0xfffe
    machine.pc = addr
    machine.f = 0
    machine.ticks_to_stop = 500_000
    machine.run()
    if not machine.halted:
        raise AssertionError("Z80 full-board selector did not return")
    source = machine.de - BOARD_BASE
    target = machine.hl - BOARD_BASE
    found = not bool(machine.f & 0x01)
    return found, source, target, machine.f


def check(path_data, board: bytearray, label: str):
    expected = expected_moves(board, 0)
    found, source, target, flags = execute(path_data, board)
    if not expected:
        if found:
            raise AssertionError(
                f"{label}: expected CF=1/no move, got source={source}, "
                f"target={target}, F={flags:#04x}")
        return
    first_source = min(src for src, _ in expected)
    legal_targets = {dst for src, dst in expected if src == first_source}
    if not found:
        raise AssertionError(f"{label}: missed legal move from {first_source}")
    if source != first_source:
        raise AssertionError(
            f"{label}: selected source {source}, expected first movable source "
            f"{first_source}")
    if target not in legal_targets:
        raise AssertionError(
            f"{label}: target {target} is not legal from {source}; "
            f"legal targets={sorted(legal_targets)}")


def main(path: str):
    path_data = assemble(path)
    cases = 0

    check(path_data, start_position(), "standard-start")
    cases += 1

    for kind in range(1, 15):
        board = empty_board()
        source = 6 * 10 + 5
        board[source] = kind
        check(path_data, board, f"piece-kind-{kind}")
        cases += 1

    # A completely occupied friendly board has no available destination.
    board = empty_board()
    for row in range(2, 11):
        for col in range(0, 9):
            board[row * 10 + col] = 1
    check(path_data, board, "no-empty-or-enemy-target")
    cases += 1

    # Edge and sentinel interactions.
    for source in (20, 28, 100, 108):
        for kind in range(1, 15):
            board = empty_board()
            board[source] = kind
            check(path_data, board, f"edge-{source}-kind-{kind}")
            cases += 1

    rng = random.Random(0x7A80)
    for index in range(60):
        board = empty_board()
        for _ in range(rng.randrange(1, 38)):
            row = rng.randrange(2, 11)
            col = rng.randrange(0, 9)
            pos = row * 10 + col
            kind = rng.randrange(1, 15)
            side = rng.randrange(2)
            board[pos] = kind | (0x80 if side else 0)
        check(path_data, board, f"random-{index}")
        cases += 1

    print(f"Z80 full-board selector passed: {len(path_data[1])} bytes; {cases} oracle cases.")


if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: z80_first_move_test.py SOURCE.asm")
    main(sys.argv[1])
