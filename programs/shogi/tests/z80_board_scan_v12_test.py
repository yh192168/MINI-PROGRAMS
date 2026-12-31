#!/usr/bin/env python3
"""Differential tests for caller-supplied-HL Z80 selector v12."""
from pathlib import Path
import hashlib
import random
import sys

from z80 import Asm, SourceFile, Z80Machine
from shogi_move_oracle import empty_board, expected_one_step_moves, move_vectors, start_position

RETURN = 0x0200
BOARD_BASE = 0x807d
BOARD = BOARD_BASE + 1
SENTINEL = 0x0f
EXPECTED_SIZE = 52
EXPECTED_CASES = 103


def compact_board(board: bytearray) -> bytearray:
    result = bytearray(board)
    for index, value in enumerate(result):
        if value == SENTINEL:
            result[index] = 0x80
        elif value == 0:
            result[index] = 0xc0
        elif value & 0x80:
            result[index] = 0xc1
        else:
            result[index] = value - 1
    return result


def assemble(path: str):
    code = Asm().assemble(SourceFile(path))
    code.resolve()
    blocks = code.encode()
    if len(blocks) != 1:
        raise AssertionError(f"expected one binary block, got {len(blocks)}")
    addr, image = blocks[0]
    if addr != 0x8000:
        raise AssertionError(f"unexpected origin: {addr:#06x}")
    if len(image) != EXPECTED_SIZE:
        raise AssertionError(
            f"unexpected Z80 image size: {len(image)} bytes "
            f"(expected {EXPECTED_SIZE})")

    symbols = {
        name: code.get_symbol(name).evaluate()
        for name in ("descriptors", "entry", "select_source",
                     "vectors_common", "vectors_knight")
    }
    expected_symbols = {
        "descriptors": 0x8000,
        "entry": 0x8010,
        "select_source": 0x8014,
        "vectors_common": 0x802a,
        "vectors_knight": 0x8032,
    }
    if symbols != expected_symbols:
        raise AssertionError(f"layout changed: {symbols!r}")

    common = symbols["vectors_common"] & 0xff
    knight = symbols["vectors_knight"] & 0xff
    expected_descriptors = bytes((
        1, common + 3,
        1, common + 3,
        2, knight,
        5, common + 3,
        6, common,
        4, common + 4,
        4, common,
        8, common,
    ))
    if image[:16] != expected_descriptors:
        raise AssertionError(
            f"descriptor table mismatch: {image[:16].hex()} != "
            f"{expected_descriptors.hex()}")

    Path("build").mkdir(exist_ok=True)
    out = Path("build/shogi-z80-board-scan-v12.bin")
    out.write_bytes(image)
    digest = hashlib.sha256(image).hexdigest()
    print(f"Z80 caller-pointer v12 image: {len(image)} bytes; SHA-256 {digest}")
    return addr, image, symbols


def execute(image: bytes, addr: int, entry: int, board: bytearray):
    if addr + len(image) > BOARD_BASE:
        raise AssertionError("Z80 program overlaps leading mailbox guard")
    machine = Z80Machine()
    machine.set_memory_block(addr, image)
    machine.set_memory_block(BOARD_BASE, b"\x80" + bytes(compact_board(board)))
    machine.set_memory_block(RETURN, b"\x76")
    machine.set_memory_block(0xfffe, RETURN.to_bytes(2, "little"))

    # Caller ABI: HL already points to board[0], with H=80h.
    machine.hl = BOARD
    machine.sp = 0xfffe
    machine.f = 0
    machine.pc = entry
    machine.ticks_to_stop = 500_000
    machine.run()
    if not machine.halted:
        raise AssertionError("Z80 scanner did not return to HALT")
    return machine.hl, machine.c, machine.f


def check(candidate, board: bytearray, label: str):
    addr, image, symbols = candidate
    target_address, source_low, flags = execute(
        image, addr, symbols["entry"], board)
    expected = expected_one_step_moves(board, 0)
    found = not bool(flags & 0x40)

    if not expected:
        if found:
            raise AssertionError(
                f"{label}: expected no Black one-step move, "
                f"got source-low={source_low:#04x}, "
                f"target={target_address:#06x}, flags={flags:#04x}")
        return

    if not found:
        raise AssertionError(f"{label}: expected a move, selector returned none")

    source = (source_low - (BOARD & 0xff)) & 0xff
    target = target_address - BOARD
    if (source, target) not in expected:
        raise AssertionError(
            f"{label}: returned {(source, target)}, "
            f"not in one-step oracle list {expected[:12]}")
    value = board[target]
    if value not in (0, 0x80) and not (0x81 <= value <= 0x88):
        raise AssertionError(f"{label}: returned blocked target {target}")


def main(path: str):
    candidate = assemble(path)
    cases = 0

    check(candidate, start_position(), "standard starting position")
    cases += 1

    for kind in range(1, 9):
        board = empty_board()
        board[6 * 10 + 5] = kind
        check(candidate, board, f"piece-kind-{kind}")
        cases += 1

    check(candidate, empty_board(), "empty board")
    cases += 1

    board = empty_board()
    board[6 * 10 + 5] = 0x81
    check(candidate, board, "White-only board")
    cases += 1

    board = empty_board()
    for row in range(2, 11):
        for col in range(9):
            board[row * 10 + col] = 1
    check(candidate, board, "solid friendly wall")
    cases += 1

    board = empty_board()
    for row in range(2, 11):
        for col in range(9):
            board[row * 10 + col] = 1
    board[7 * 10 + 4] = 0
    check(candidate, board, "many rejected sources before unique legal pawn")
    cases += 1

    board = empty_board()
    board[2 * 10] = 3
    check(candidate, board, "upper-left knight sentinel guard")
    cases += 1

    for kind in range(1, 9):
        for vector_index, (dr, dc, _limit) in enumerate(move_vectors(kind, 0)):
            board = empty_board()
            for row in range(2, 11):
                for col in range(9):
                    board[row * 10 + col] = SENTINEL
            source = 6 * 10 + 4
            target = (6 + dr) * 10 + 4 + dc
            board[source] = kind
            board[target] = 0 if vector_index % 2 == 0 else 0x81
            check(candidate, board, f"direction-{kind}-{vector_index}")
            cases += 1

    rng = random.Random(0x80B)
    for index in range(58):
        board = empty_board()
        for _ in range(rng.randrange(1, 35)):
            row = rng.randrange(2, 11)
            col = rng.randrange(0, 9)
            kind = rng.randrange(1, 9)
            side = rng.randrange(2)
            board[row * 10 + col] = kind | (0x80 if side else 0)
        check(candidate, board, f"random-{index}")
        cases += 1

    if cases != EXPECTED_CASES:
        raise AssertionError(f"test count changed unexpectedly: {cases}")
    print(f"Z80 caller-pointer v12 selector passed: {len(candidate[1])} bytes; "
          f"{cases} oracle cases.")


if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: z80_board_scan_v12_test.py SOURCE.asm")
    main(sys.argv[1])
