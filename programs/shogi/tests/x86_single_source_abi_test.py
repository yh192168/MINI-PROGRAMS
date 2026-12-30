#!/usr/bin/env python3
"""Differential test for the 25-byte 8086 selector with the Z80 v2 ABI."""
from pathlib import Path
from collections import Counter
import hashlib
import random
import sys

from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_INTR
from unicorn.x86_const import (
    UC_X86_REG_BX, UC_X86_REG_CS, UC_X86_REG_CX, UC_X86_REG_DS,
    UC_X86_REG_DI, UC_X86_REG_EFLAGS, UC_X86_REG_ES, UC_X86_REG_IP, UC_X86_REG_SI,
    UC_X86_REG_SP, UC_X86_REG_SS,
)
from shogi_move_oracle import SENTINEL, empty_board, expected_moves, start_position

LOAD = 0x0100
RETURN = 0x0200
BOARD_BASE = 0x2000
BOARD = BOARD_BASE + 1
COMMON = LOAD + 16
KNIGHT = COMMON + 8

# Direction-list slices match z80_single_source_v2_test.py exactly.
TABLES = {
    1: (COMMON + 3, 1),
    2: (COMMON + 3, 1),
    3: (KNIGHT, 2),
    4: (COMMON + 3, 5),
    5: (COMMON, 6),
    6: (COMMON + 4, 4),
    7: (COMMON, 4),
    8: (COMMON, 8),
    9: (COMMON, 6),
    10: (COMMON, 6),
    11: (COMMON, 6),
    12: (COMMON, 6),
    13: (COMMON, 8),
    14: (COMMON, 8),
}


def compact_board(board: bytearray) -> bytearray:
    result = bytearray(board)
    for index, value in enumerate(result):
        if value == SENTINEL:
            result[index] = 0xff
        elif value == 0 or value & 0x80:
            result[index] = 0
    return result


def run(image: bytes, board: bytearray, source: int, table: int, count: int):
    if len(image) != 26:
        raise AssertionError(f"expected 26-byte image, got {len(image)}")
    machine = Uc(UC_ARCH_X86, UC_MODE_16)
    machine.mem_map(0, 0x10000)
    machine.mem_write(0, bytes([0xa5]) * 0x10000)
    machine.mem_write(LOAD, image)
    machine.mem_write(RETURN, b"\xcd\x20")
    machine.mem_write(0xfffe, RETURN.to_bytes(2, "little"))
    machine.mem_write(BOARD_BASE, b"\xff" + bytes(compact_board(board)))
    for reg in (UC_X86_REG_CS, UC_X86_REG_DS, UC_X86_REG_ES, UC_X86_REG_SS):
        machine.reg_write(reg, 0)
    machine.reg_write(UC_X86_REG_SP, 0xfffe)
    machine.reg_write(UC_X86_REG_IP, LOAD)
    machine.reg_write(UC_X86_REG_BX, BOARD + source)
    machine.reg_write(UC_X86_REG_DI, table)
    machine.reg_write(UC_X86_REG_CX, count)
    machine.reg_write(UC_X86_REG_EFLAGS, 0x400)  # hostile DF=1; CLD must clear it
    exits = []

    def on_interrupt(emu, number, _data):
        exits.append(number)
        if number == 0x20:
            emu.emu_stop()
        else:
            raise RuntimeError(f"unexpected interrupt {number:#x}")

    machine.hook_add(UC_HOOK_INTR, on_interrupt)
    machine.emu_start(LOAD, 0x10000, timeout=1_000_000, count=10_000)
    if exits != [0x20]:
        raise AssertionError(f"selector did not return: interrupts={exits!r}")
    target = machine.reg_read(UC_X86_REG_SI)
    remaining = machine.reg_read(UC_X86_REG_CX)
    flags = machine.reg_read(UC_X86_REG_EFLAGS)
    return target, remaining, bool(flags & 0x40)


def check(image: bytes, board: bytearray, source: int, label: str):
    kind = board[source]
    if kind not in range(1, 15):
        raise AssertionError(f"{label}: expected an unpromoted Black source")
    table, count = TABLES[kind]
    target_address, remaining, found = run(image, board, source, table, count)
    expected = [dst for src, dst in expected_moves(board, 0) if src == source]
    if not expected:
        if found or remaining != 0:
            raise AssertionError(
                f"{label}: expected no move, got ZF={int(found)} CX={remaining}")
        return
    target = target_address - BOARD
    if not found or target not in expected:
        raise AssertionError(
            f"{label}: returned {target}, expected one of {expected}, "
            f"ZF={int(found)} CX={remaining}")


def main(path: str):
    image = Path(path).read_bytes()
    digest = hashlib.sha256(image).hexdigest()
    print(f"8086 image: {len(image)} bytes; SHA-256 {digest}")
    cases = 0

    board = start_position()
    check(image, board, 80, "start-pawn")
    cases += 1
    check(image, board, 100, "start-lance")
    cases += 1

    for kind in range(1, 15):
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
    check(image, board, source, "all-knight-targets-blocked")
    cases += 1

    rng = random.Random(0x80B)
    for index in range(60):
        board = empty_board()
        row = rng.randrange(3, 10)
        col = rng.randrange(1, 8)
        source = row * 10 + col
        board[source] = rng.randrange(1, 15)
        for _ in range(rng.randrange(1, 30)):
            r = rng.randrange(2, 11)
            c = rng.randrange(0, 9)
            pos = r * 10 + c
            if pos == source:
                continue
            other = rng.randrange(1, 15)
            side = rng.randrange(2)
            board[pos] = other | (0x80 if side else 0)
        check(image, board, source, f"random-{index}")
        cases += 1

    print(f"8086 same-ABI selector passed: {len(image)} bytes; {cases} oracle cases.")


if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: x86_single_source_abi_test.py SELECTOR.COM")
    main(sys.argv[1])
