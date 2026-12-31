#!/usr/bin/env python3
"""Run an MDL-produced Z80 image against the independent one-step Shogi oracle."""
from pathlib import Path
import hashlib
import random
import sys

from z80 import Asm, SourceFile, Z80Machine
from shogi_move_oracle import empty_board, expected_one_step_moves, move_vectors, start_position

RETURN = 0x0200
BOARD_BASE = 0x807d
BOARD = BOARD_BASE + 1
BOARD_BYTES = 130
SENTINEL = 0x0f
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
    if addr + len(image) > BOARD_BASE:
        raise AssertionError(
            f"optimized image overlaps caller guard: "
            f"{addr + len(image):#06x} > {BOARD_BASE:#06x}")

    try:
        entry = code.get_symbol("entry").evaluate()
    except Exception as exc:
        raise AssertionError(
            "MDL output did not preserve the entry label") from exc

    Path("build").mkdir(exist_ok=True)
    out = Path("build") / (Path(path).stem + ".bin")
    out.write_bytes(image)
    digest = hashlib.sha256(image).hexdigest()
    print(
        f"MDL candidate {Path(path).name}: {len(image)} bytes; "
        f"entry={entry:#06x}; SHA-256 {digest}"
    )
    print(f"Difference from verified 55-byte baseline: {len(image)-55:+d} bytes")
    return addr, image, entry


def execute(image: bytes, addr: int, entry: int, board: bytearray):
    machine = Z80Machine()
    machine.set_memory_block(addr, image)
    machine.set_memory_block(BOARD_BASE, b"\x80" + bytes(compact_board(board)))
    machine.set_memory_block(RETURN, b"\x76")
    machine.set_memory_block(0xfffe, RETURN.to_bytes(2, "little"))

    machine.hl = BOARD
    machine.sp = 0xfffe
    machine.f = 0
    machine.pc = entry
    machine.ticks_to_stop = 500_000
    machine.run()
    if not machine.halted:
        raise AssertionError("optimized Z80 image did not return to HALT")
    return machine.hl, machine.c, machine.f


def check(candidate, board: bytearray, label: str):
    addr, image, entry = candidate
    target_address, source_low, flags = execute(image, addr, entry, board)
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

    # Exhaustively isolate every one-step direction for all eight kinds.
    # Alternate empty targets and White-occupied (capturable) targets.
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
            check(path_data, board, f"direction-{kind}-{vector_index}")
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
    print(f"MDL candidate passed {cases} independent one-step Shogi oracle cases.")


if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: z80_mdl_candidate_test.py OPTIMIZED.asm")
    main(sys.argv[1])
