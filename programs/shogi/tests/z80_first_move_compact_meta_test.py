#!/usr/bin/env python3
"""Z80 compact-metadata selector with B status, independent Shogi oracle."""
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

# Black piece metadata: bit 7 is the sign marker; bits 4..6 are
# the direction-data offset; bits 0..3 are the direction count.
META = {
    1: 0xD1, 2: 0xD1, 3: 0x82, 4: 0xD5,
    5: 0xA6, 6: 0xE4, 7: 0xA4, 8: 0xA8,
    9: 0xA6, 10: 0xA6, 11: 0xA6, 12: 0xA6,
    13: 0xA8, 14: 0xA8,
}


def compact_page(board: bytearray) -> bytes:
    page = bytearray([0x7f] * BOARD_BYTES)
    for index, value in enumerate(board):
        if value == SENTINEL:
            page[index] = 0x7f
        elif value == 0 or value & 0x80:
            page[index] = 0
        else:
            page[index] = META[value & 0x0f]
    # This one-entry dummy piece forces B=0 after a complete no-move scan.
    page[0xff] = 0x81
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
    if len(image) != 47:
        raise AssertionError(
            f"unexpected compact-meta Z80 image: {len(image)} bytes (expected 47)")
    Path("build").mkdir(exist_ok=True)
    Path("build/shogi-z80-first-move-compact-meta.bin").write_bytes(image)
    digest = hashlib.sha256(image).hexdigest()
    print(f"Z80 compact-meta B-status image: {len(image)} bytes; SHA-256 {digest}")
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
        raise AssertionError("Z80 compact-meta selector did not return")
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

    rng = random.Random(0x47A80)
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

    print(f"Z80 compact-meta selector passed: {len(path_data[1])} bytes; {cases} oracle cases.")


if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: z80_first_move_compact_meta_test.py SOURCE.asm")
    main(sys.argv[1])
