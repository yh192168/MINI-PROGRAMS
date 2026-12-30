#!/usr/bin/env python3
"""Z80 sign-packed full-board selector with B-register status."""
from pathlib import Path
import hashlib
import random
import sys

from z80 import Asm, SourceFile, Z80Machine
from shogi_move_oracle import empty_board, expected_moves, start_position, SENTINEL

ORG = 0x8000
ENTRY = ORG + 10
RETURN = 0x0200
BOARD_BASE = 0x2000
BOARD_BYTES = 256

META = {
    1: 0x83, 2: 0x83, 3: 0x98, 4: 0xC3,
    5: 0xD0, 6: 0xB4, 7: 0xB0, 8: 0xF0,
    9: 0xD0, 10: 0xD0, 11: 0xD0, 12: 0xD0,
    13: 0xF0, 14: 0xF0,
}
SENTINEL_BYTE = 0x7f


def compact_page(board: bytearray) -> bytes:
    page = bytearray([SENTINEL_BYTE] * BOARD_BYTES)
    for index, value in enumerate(board):
        if value == SENTINEL:
            page[index] = SENTINEL_BYTE
        elif value == 0 or value & 0x80:
            page[index] = 0
        else:
            page[index] = META[value & 0x0f]
    # Reserved final scan byte invokes a harmless one-entry dummy selector
    # and guarantees B=0 after an exhaustive no-move scan.
    page[0xff] = 0x80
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
    if len(image) != 48:
        raise AssertionError(
            f"unexpected B-status Z80 image: {len(image)} bytes (expected 48)")
    Path("build").mkdir(exist_ok=True)
    Path("build/shogi-z80-first-move-status-b.bin").write_bytes(image)
    digest = hashlib.sha256(image).hexdigest()
    print(f"Z80 B-status full-board image: {len(image)} bytes; SHA-256 {digest}")
    return addr, image


def execute(path_data, board: bytearray):
    addr, image = path_data
    machine = Z80Machine()
    machine.set_memory_block(addr, image)
    machine.set_memory_block(BOARD_BASE, compact_page(board))
    machine.set_memory_block(RETURN, b"\x76")
    machine.set_memory_block(0xfffe, RETURN.to_bytes(2, "little"))
    machine.sp = 0xfffe
    machine.pc = ENTRY
    machine.f = 0
    machine.ticks_to_stop = 500_000
    machine.run()
    if not machine.halted:
        raise AssertionError("Z80 B-status selector did not return")
    return machine.b, machine.c, machine.hl - BOARD_BASE, machine.f


def check(path_data, board: bytearray, label: str):
    expected = expected_moves(board, 0)
    remaining, source, target, flags = execute(path_data, board)
    if not expected:
        if remaining != 0:
            raise AssertionError(
                f"{label}: expected B=0/no move, got B={remaining}, "
                f"source={source}, target={target}, F={flags:#04x}")
        return
    first_source = min(src for src, _ in expected)
    targets = {dst for src, dst in expected if src == first_source}
    if remaining == 0:
        raise AssertionError(f"{label}: missed candidate from {first_source}")
    if source != first_source:
        raise AssertionError(f"{label}: source {source}, expected {first_source}")
    if target not in targets:
        raise AssertionError(
            f"{label}: target {target} not in {sorted(targets)}")


def main(path: str):
    path_data = assemble(path)
    cases = 0
    check(path_data, start_position(), "standard-start")
    cases += 1

    for kind in range(1, 15):
        board = empty_board()
        board[65] = kind
        check(path_data, board, f"piece-kind-{kind}")
        cases += 1

    board = empty_board()
    for row in range(2, 11):
        for col in range(9):
            board[row * 10 + col] = 1
    check(path_data, board, "no-open-target")
    cases += 1

    for source in (20, 28, 100, 108):
        for kind in range(1, 15):
            board = empty_board()
            board[source] = kind
            check(path_data, board, f"edge-{source}-kind-{kind}")
            cases += 1

    rng = random.Random(0x47B80)
    for index in range(60):
        board = empty_board()
        for _ in range(rng.randrange(1, 38)):
            row = rng.randrange(2, 11)
            col = rng.randrange(9)
            pos = row * 10 + col
            kind = rng.randrange(1, 15)
            side = rng.randrange(2)
            board[pos] = kind | (0x80 if side else 0)
        check(path_data, board, f"random-{index}")
        cases += 1

    print(f"Z80 B-status selector passed: {len(path_data[1])} bytes; {cases} oracle cases.")


if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: z80_first_move_status_b_test.py SOURCE.asm")
    main(sys.argv[1])
