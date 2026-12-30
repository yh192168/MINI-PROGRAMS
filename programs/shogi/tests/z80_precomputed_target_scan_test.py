#!/usr/bin/env python3
"""Differential tests for the 9-byte Z80 precomputed-target scan helper."""
from pathlib import Path
import hashlib
import random
import sys

from z80 import Asm, SourceFile, Z80Machine
from shogi_move_oracle import (
    SENTINEL, empty_board, expected_moves, move_vectors, start_position,
)

RETURN = 0x0200
BOARD_BASE = 0x2000
BOARD = BOARD_BASE + 1
LIST = 0x1000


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


def candidate_targets(board: bytearray, source: int) -> list[int]:
    """Expand the selected piece's geometric rays into target-square indices."""
    kind = board[source] & 15
    targets = []
    for dr, dc, limit in move_vectors(kind, 0):
        target = source
        for _ in range(limit):
            target += dr * 10 + dc
            occupant = board[target]
            if occupant == SENTINEL:
                break
            targets.append(target)
            if occupant:
                break
    return targets


def assemble(path: str):
    source = SourceFile(path)
    code = Asm().assemble(source)
    code.resolve()
    blocks = code.encode()
    if len(blocks) != 1:
        raise AssertionError(f"expected one binary block, got {len(blocks)}")
    addr, image = blocks[0]
    if len(image) != 9:
        raise AssertionError(f"expected 9-byte helper, got {len(image)}")
    expected = bytes.fromhex("1a 13 6f 7e b7 c8 10 f8 c9")
    if image != expected:
        raise AssertionError(
            f"unexpected Z80 opcodes: {image.hex(' ')} (expected {expected.hex(' ')})")
    Path("build").mkdir(exist_ok=True)
    Path("build/shogi-z80-precomputed-target-scan.bin").write_bytes(image)
    digest = hashlib.sha256(image).hexdigest()
    print(f"Z80 precomputed-target helper: {len(image)} bytes; SHA-256 {digest}")
    return addr, image


def execute(image: bytes, addr: int, board: bytearray, targets: list[int]):
    if not targets:
        raise ValueError("caller must handle an empty candidate list")
    if len(targets) > 255:
        raise ValueError("candidate list exceeds the 8-bit count ABI")
    machine = Z80Machine()
    machine.set_memory_block(addr, image)
    machine.set_memory_block(BOARD_BASE, b"\xff" + bytes(compact_board(board)))
    machine.set_memory_block(LIST, bytes((BOARD + target) & 0xff for target in targets))
    machine.set_memory_block(RETURN, b"\x76")
    machine.set_memory_block(0xfffe, RETURN.to_bytes(2, "little"))
    machine.hl = BOARD  # Set H to the board page; L is overwritten by the helper.
    machine.de = LIST
    machine.b = len(targets)
    machine.sp = 0xfffe
    machine.f = 0
    machine.pc = addr
    machine.ticks_to_stop = 100_000
    machine.run()
    if not machine.halted:
        raise AssertionError("helper did not return to HALT")
    return machine.hl, machine.b, machine.f


def check(path_data, board: bytearray, source: int, label: str):
    addr, image = path_data
    targets = candidate_targets(board, source)
    expected = [dst for src, dst in expected_moves(board, 0) if src == source]
    if not targets:
        if expected:
            raise AssertionError(f"{label}: oracle has moves but caller list is empty")
        return
    result_hl, remaining, flags = execute(image, addr, board, targets)
    found = bool(flags & 0x40)
    if not expected:
        if found or remaining != 0:
            raise AssertionError(
                f"{label}: expected no available target, got Z={int(found)}, B={remaining}")
        return
    if not found or remaining == 0:
        raise AssertionError(
            f"{label}: expected a target, got Z={int(found)}, B={remaining}")
    target = result_hl - BOARD
    if target not in expected:
        raise AssertionError(f"{label}: target {target} not in oracle moves {expected}")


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
    board[source] = 3
    for delta in (-11, -10, -9, -1, 1, 9, 10, 11, -21, -19):
        board[source + delta] = 1
    check(path_data, board, source, "all-targets-blocked")
    cases += 1

    rng = random.Random(0x9A12)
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
            board[pos] = other_kind | (0x80 if rng.randrange(2) else 0)
        check(path_data, board, source, f"random-{index}")
        cases += 1

    print(f"Z80 precomputed-target scan passed: 9 bytes; {cases} oracle cases.")


if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: z80_precomputed_target_scan_test.py SOURCE.asm")
    main(sys.argv[1])
