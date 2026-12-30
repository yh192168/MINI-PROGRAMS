#!/usr/bin/env python3
"""Independent oracle tests for the 61-byte occupancy-only XLAT selector."""
from pathlib import Path
import random
import sys

from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_INTR, UC_HOOK_CODE
from unicorn.x86_const import (
    UC_X86_REG_CS, UC_X86_REG_DS, UC_X86_REG_ES, UC_X86_REG_SS,
    UC_X86_REG_SP, UC_X86_REG_IP, UC_X86_REG_EFLAGS, UC_X86_REG_AX,
    UC_X86_REG_DI, UC_X86_REG_BP, UC_X86_REG_BX, UC_X86_REG_SI, UC_X86_REG_CX,
)

from dos8086_movegen_test import BACK, expected_moves

LOAD = 0x100
MEMORY_SIZE = 0x10000
BOARD_BASE = 0x1000
BOARD = 0x1001
BOARD_BYTES = 130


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
    # The reference uses 0x0f for sentinels and 0 for empty squares.
    converted = bytearray(board)
    for i, value in enumerate(converted):
        if value == 0:
            converted[i] = 0x0f
        elif value == 0x80:
            converted[i] = 0
    return converted


def run(image: bytes, board: bytearray) -> int:
    if len(image) >= BOARD_BASE - LOAD:
        raise AssertionError("COM image overlaps board workspace")
    emu = Uc(UC_ARCH_X86, UC_MODE_16)
    emu.mem_map(0, MEMORY_SIZE)
    emu.mem_write(0, bytes([0xA5]) * MEMORY_SIZE)
    emu.mem_write(LOAD, image)
    emu.mem_write(0, b"\xcd\x20")
    emu.mem_write(0xFFFE, b"\x00\x00")
    compact = bytearray(board)
    for index, value in enumerate(compact):
        if value == 0:
            compact[index] = 0xff  # sentinel
        elif value & 0x80:
            compact[index] = 0x80  # empty and every White piece share occupancy class
        else:
            compact[index] = {1: 1, 2: 1, 3: 0, 4: 2, 5: 3, 6: 4, 7: 5, 8: 6}[value]
    emu.mem_write(BOARD_BASE, b'\x00' + bytes(compact))
    mask_bytes = bytes([0, 2, 0xa7, 0x5f, 0xa5, 0x5a, 0xff])
    direction_bytes = bytes([0xf5, 0xf6, 0xf7, 0xff, 0x01, 0x09, 0x0a, 0x0b, 0xeb, 0xed])
    mask_offset = image.find(mask_bytes)
    direction_offset = image.find(direction_bytes)
    if mask_offset < 0 or image.find(mask_bytes, mask_offset + 1) >= 0:
        raise AssertionError("unique piece mask table not found")
    if direction_offset < 0 or image.find(direction_bytes, direction_offset + 1) >= 0:
        raise AssertionError("unique direction table not found")
    for reg in (UC_X86_REG_CS, UC_X86_REG_DS, UC_X86_REG_ES, UC_X86_REG_SS):
        emu.reg_write(reg, 0)
    emu.reg_write(UC_X86_REG_SP, 0xFFFE)
    emu.reg_write(UC_X86_REG_EFLAGS, 0x000)
    emu.reg_write(UC_X86_REG_DI, BOARD)
    emu.reg_write(UC_X86_REG_CX, BOARD_BYTES)
    emu.reg_write(UC_X86_REG_BX, LOAD + mask_offset)
    emu.reg_write(UC_X86_REG_BP, LOAD + direction_offset)
    emu.reg_write(UC_X86_REG_IP, LOAD)
    exits = []
    trace = []

    def trace_code(machine, address, _size, _user_data):
        di = machine.reg_read(UC_X86_REG_DI)
        if di == 0x101c and len(trace) < 80:
            bx = machine.reg_read(UC_X86_REG_BX)
            si = machine.reg_read(UC_X86_REG_SI)
            ax = machine.reg_read(UC_X86_REG_AX)
            cx = machine.reg_read(UC_X86_REG_CX)
            src = bytes(machine.mem_read(di, 1))[0]
            direction = bytes(machine.mem_read(si, 1))[0]
            target = bytes(machine.mem_read(bx, 1))[0]
            trace.append((hex(address), hex(ax), hex(bx), hex(si), hex(cx), src, direction, target))

    def interrupt(machine, number, _data):
        if number == 0x20:
            exits.append(number)
            machine.emu_stop()
        else:
            raise AssertionError(f"unexpected interrupt {number:#x}")

    emu.hook_add(UC_HOOK_CODE, trace_code)
    emu.hook_add(UC_HOOK_INTR, interrupt)
    emu.emu_start(LOAD, MEMORY_SIZE, timeout=2_000_000, count=500_000)
    if exits != [0x20]:
        raise AssertionError(f"COM did not return to DOS: {exits!r}")
    return (emu.reg_read(UC_X86_REG_DI), emu.reg_read(UC_X86_REG_BX), emu.reg_read(UC_X86_REG_EFLAGS) & 1), trace


def check(image: bytes, board: bytearray, label: str):
    (target, source, carry), trace = run(image, board)
    expected = expected_moves(oracle_board(board), 0)
    if not expected:
        if carry != 1:
            raise AssertionError(f"{label}: expected CF=1, got DI={source:04x} BX={target:04x}")
        return
    if carry != 0:
        raise AssertionError(f"{label}: expected CF=0, got CF={carry}")
    move = (source - BOARD, target - BOARD)
    if move not in expected:
        raise AssertionError(f"{label}: returned {move}, not in {expected[:8]}; trace={trace}")
    src, dst = move
    if board[src] not in range(1, 9):
        raise AssertionError(f"{label}: returned non-Black source {src}")
    if board[dst] not in (0, 0x80) and not (0x81 <= board[dst] <= 0x88):
        raise AssertionError(f"{label}: returned blocked target {dst}")


def main(path: str):
    image = Path(path).read_bytes()
    cases = 0

    check(image, start_position(), "standard starting position")
    cases += 1

    for kind in range(1, 9):
        b = mailbox()
        b[6 * 10 + 5] = kind
        check(image, b, f"piece-kind-{kind}")
        cases += 1

    # Empty and White-only boards must return no Black move.
    check(image, mailbox(), "empty board")
    cases += 1
    b = mailbox()
    b[6 * 10 + 5] = 0x81
    check(image, b, "White-only board")
    cases += 1

    rng = random.Random(0x100B)
    for n in range(60):
        b = mailbox()
        for _ in range(rng.randrange(1, 35)):
            row = rng.randrange(2, 11)
            col = rng.randrange(0, 9)
            kind = rng.randrange(1, 9)
            side = rng.randrange(2)
            b[row * 10 + col] = kind | (0x80 if side else 0)
        check(image, b, f"random-{n}")
        cases += 1

    print(f"First-move selector passed: {len(image)} bytes; {cases} oracle cases.")


if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: shogi_first_move_xlat3_test.py XLAT3.COM")
    main(sys.argv[1])
