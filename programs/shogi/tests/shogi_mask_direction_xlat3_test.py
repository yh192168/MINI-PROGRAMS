#!/usr/bin/env python3
"""Independent-oracle tests for the CX-status generic caller-mask selector."""
from pathlib import Path
import random
import sys

from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_INTR
from unicorn.x86_const import (
    UC_X86_REG_CS, UC_X86_REG_DS, UC_X86_REG_ES, UC_X86_REG_SS,
    UC_X86_REG_SP, UC_X86_REG_IP, UC_X86_REG_EFLAGS, UC_X86_REG_DI,
    UC_X86_REG_BX, UC_X86_REG_SI, UC_X86_REG_CX, UC_X86_REG_DX,
)
from dos8086_movegen_test import BACK, expected_moves

LOAD = 0x100
MEMORY_SIZE = 0x10000
BOARD_BASE = 0x1000
BOARD = 0x1001
BOARD_BYTES = 130

# Direction bit order matches the eight-byte table embedded in the payload.
MASK = {
    1: 0x0002,  # Pawn/Lance, one step forward
    2: 0x0002,
    3: 0x0005,  # Knight reuses -11/-9; caller pre-biases DI by -10
    4: 0x00a7,  # Silver
    5: 0x005f,  # Gold
    6: 0x00a5,  # Bishop, one diagonal step
    7: 0x005a,  # Rook, one orthogonal step
    8: 0x00ff,  # King
}


def mailbox():
    b = bytearray(BOARD_BYTES)
    for row in range(2, 11):
        b[row * 10:row * 10 + 9] = bytes([0x80] * 9)
    return b


def start_position():
    b = mailbox()
    b[20:29] = bytes(p | 0x80 for p in BACK)
    b[31] = 0x87
    b[37] = 0x86
    b[40:49] = bytes([0x81] * 9)
    b[80:89] = bytes([1] * 9)
    b[91] = 6
    b[97] = 7
    b[100:109] = bytes(BACK)
    return b


def oracle_board(board: bytearray) -> bytearray:
    converted = bytearray(board)
    for i, value in enumerate(converted):
        if value == 0:
            converted[i] = 0x0f
        elif value == 0x80:
            converted[i] = 0
    return converted


def compact_board(board: bytearray) -> bytearray:
    out = bytearray(board)
    for i, value in enumerate(out):
        if value == 0:
            out[i] = 0xff
        elif value & 0x80:
            out[i] = 0x80
        else:
            out[i] = 1
    return out


def run(image: bytes, board: bytearray, source: int):
    if len(image) >= BOARD_BASE - LOAD:
        raise AssertionError("COM image overlaps board workspace")
    direction_bytes = bytes([0xf5, 0xf6, 0xf7, 0xff, 0x01, 0x09, 0x0a, 0x0b])
    direction_offset = image.find(direction_bytes)
    if direction_offset < 0 or image.find(direction_bytes, direction_offset + 1) >= 0:
        raise AssertionError("unique direction table not found")

    emu = Uc(UC_ARCH_X86, UC_MODE_16)
    emu.mem_map(0, MEMORY_SIZE)
    emu.mem_write(0, bytes([0xa5]) * MEMORY_SIZE)
    emu.mem_write(LOAD, image)
    emu.mem_write(0, b"\xcd\x20")
    emu.mem_write(0xfffe, b"\x00\x00")
    emu.mem_write(BOARD_BASE, b"\x00" + bytes(compact_board(board)))
    for reg in (UC_X86_REG_CS, UC_X86_REG_DS, UC_X86_REG_ES, UC_X86_REG_SS):
        emu.reg_write(reg, 0)
    emu.reg_write(UC_X86_REG_SP, 0xfffe)
    emu.reg_write(UC_X86_REG_EFLAGS, 0)
    emu.reg_write(UC_X86_REG_DI, BOARD + source - (10 if board[source] == 3 else 0))
    emu.reg_write(UC_X86_REG_SI, LOAD + direction_offset)
    emu.reg_write(UC_X86_REG_CX, 8)
    emu.reg_write(UC_X86_REG_DX, MASK[board[source]])
    emu.reg_write(UC_X86_REG_IP, LOAD)
    exits = []

    def interrupt(machine, number, _data):
        if number == 0x20:
            exits.append(number)
            machine.emu_stop()
        else:
            raise AssertionError(f"unexpected interrupt {number:#x}")

    emu.hook_add(UC_HOOK_INTR, interrupt)
    emu.emu_start(LOAD, MEMORY_SIZE, timeout=2_000_000, count=100_000)
    if exits != [0x20]:
        raise AssertionError("routine did not return to DOS")
    return (
        emu.reg_read(UC_X86_REG_DI),
        emu.reg_read(UC_X86_REG_BX),
        emu.reg_read(UC_X86_REG_CX),
    )


def check(image: bytes, board: bytearray, source: int, label: str):
    if board[source] not in range(1, 9):
        raise AssertionError(f"{label}: source must be a Black piece")
    got_source, got_target, remaining = run(image, board, source)
    expected = [dst for src, dst in expected_moves(oracle_board(board), 0) if src == source]
    if not expected:
        if remaining != 0:
            raise AssertionError(f"{label}: expected CX=0, got CX={remaining}")
        return
    if remaining == 0:
        raise AssertionError(f"{label}: expected CX>0 on a found move")
    if got_source != BOARD + source - (10 if board[source] == 3 else 0):
        raise AssertionError(f"{label}: source pointer changed: {got_source:04x}")
    target = got_target - BOARD
    if target not in expected:
        raise AssertionError(f"{label}: target {target} not in {expected}")
    value = board[target]
    if value not in (0, 0x80) and not (0x81 <= value <= 0x88):
        raise AssertionError(f"{label}: target is blocked ({value:#x})")


def main(path: str):
    image = Path(path).read_bytes()
    cases = 0

    b = start_position()
    check(image, b, 80, "start-pawn")
    cases += 1
    check(image, b, 100, "start-rook")
    cases += 1

    for kind in range(1, 9):
        b = mailbox()
        source = 6 * 10 + 5
        b[source] = kind
        check(image, b, source, f"piece-kind-{kind}")
        cases += 1

    b = mailbox()
    source = 6 * 10 + 5
    b[source] = 3
    for delta in (-11, -10, -9, -1, 1, 9, 10, 11, -21, -19):
        b[source + delta] = 1
    check(image, b, source, "all-targets-blocked")
    cases += 1

    for kind in range(1, 9):
        for col in (0, 8):
            b = mailbox()
            source = 4 * 10 + col
            b[source] = kind
            check(image, b, source, f"file-edge-{kind}-{col}")
            cases += 1

    for col in (0, 8):
        b = mailbox()
        source = 2 * 10 + col
        b[source] = 3
        check(image, b, source, f"knight-top-corner-{col}")
        cases += 1

    rng = random.Random(0x29B)
    for n in range(60):
        b = mailbox()
        row = rng.randrange(3, 10)
        col = rng.randrange(1, 8)
        source = row * 10 + col
        kind = rng.randrange(1, 9)
        b[source] = kind
        for _ in range(rng.randrange(1, 30)):
            r = rng.randrange(2, 11)
            c = rng.randrange(0, 9)
            pos = r * 10 + c
            if pos == source:
                continue
            other_kind = rng.randrange(1, 9)
            side = rng.randrange(2)
            b[pos] = other_kind | (0x80 if side else 0)
        check(image, b, source, f"random-{n}")
        cases += 1

    print(f"CX-status mask selector passed: {len(image)} bytes; {cases} oracle cases.")


if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: shogi_mask_direction_xlat3_test.py IMAGE.COM")
    main(sys.argv[1])
