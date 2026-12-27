#!/usr/bin/env python3
"""Independent Unicorn oracle tests for the 8086 knight generators."""
from __future__ import annotations
import random
import sys
from pathlib import Path
from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_CODE
from unicorn.x86_const import (
    UC_X86_REG_BP, UC_X86_REG_BX, UC_X86_REG_CX, UC_X86_REG_DI,
    UC_X86_REG_DS, UC_X86_REG_EFLAGS, UC_X86_REG_ES, UC_X86_REG_IP,
    UC_X86_REG_SI, UC_X86_REG_SP,
)

LOAD = 0x100
BOARD = 0x1000
OUT = 0x2000
RETURN = 0x3000
MEMORY = 0x10000
DELTAS = (-33, -31, -18, -14, 14, 18, 31, 33)


def oracle(board: bytes, source: int) -> list[int]:
    result = []
    for delta in DELTAS:
        target = source + delta
        if 0 <= target < 128 and not (target & 0x88) and board[target] != 1:
            result.append(target)
    return result


def emulate(code: bytes, board: bytes, source: int, mode: str) -> list[int]:
    if len(board) != 128:
        raise ValueError("board must be exactly 128 bytes")
    if source < 0 or source >= 128 or (source & 0x88):
        raise ValueError(f"invalid 0x88 source square: {source:#x}")
    if len(code) > BOARD - LOAD:
        raise ValueError("code overlaps board workspace")

    uc = Uc(UC_ARCH_X86, UC_MODE_16)
    uc.mem_map(0, MEMORY)
    uc.mem_write(LOAD, code)
    uc.mem_write(BOARD, board)
    uc.reg_write(UC_X86_REG_DS, 0)
    uc.reg_write(UC_X86_REG_ES, 0)
    uc.reg_write(UC_X86_REG_BP, source)
    uc.reg_write(UC_X86_REG_DI, OUT)
    uc.reg_write(UC_X86_REG_SP, 0xFEFE)
    uc.reg_write(UC_X86_REG_EFLAGS, 0)
    if mode == "preloaded":
        uc.reg_write(UC_X86_REG_BX, BOARD)
        uc.reg_write(UC_X86_REG_SI, LOAD + len(code) - 8)
        uc.reg_write(UC_X86_REG_CX, 8)
    elif mode == "standard":
        uc.reg_write(UC_X86_REG_BX, 0xA55A)
        uc.reg_write(UC_X86_REG_SI, 0x4321)
        uc.reg_write(UC_X86_REG_CX, 0xBEEF)
    else:
        raise ValueError(f"unknown profile: {mode}")
    uc.mem_write(0xFEFE, RETURN.to_bytes(2, "little"))
    uc.reg_write(UC_X86_REG_IP, LOAD)

    reached_return = []

    def on_code(machine, address, size, _data):
        if address == RETURN:
            reached_return.append(True)
            machine.emu_stop()

    uc.hook_add(UC_HOOK_CODE, on_code)
    uc.emu_start(LOAD, MEMORY - 1, timeout=1_000_000, count=1000)

    if not reached_return:
        raise AssertionError("generator did not return to caller")
    end = uc.reg_read(UC_X86_REG_DI)
    count = (end - OUT) // 2
    if count > 8 or end != OUT + 2 * count:
        raise AssertionError(f"bad result pointer: DI={end:#x}")
    if uc.reg_read(UC_X86_REG_CX) != 0:
        raise AssertionError("loop counter was not exhausted")
    raw = bytes(uc.mem_read(OUT, 2 * count))
    return [int.from_bytes(raw[i:i + 2], "little") for i in range(0, len(raw), 2)]


def make_board(rng: random.Random) -> bytes:
    board = bytearray(128)
    for square in range(128):
        if square & 0x88:
            board[square] = 0xFF
        else:
            board[square] = rng.choice((0, 0, 0, 1, 2))
    return bytes(board)


def main() -> None:
    if len(sys.argv) != 3:
        raise SystemExit("usage: knight_moves_test.py EXECUTABLE standard|preloaded")
    path, mode = sys.argv[1:]
    code = Path(path).read_bytes()
    expected_size = 35 if mode == "standard" else 27
    if len(code) != expected_size:
        raise AssertionError(f"expected {expected_size}-byte candidate, got {len(code)}")
    if code[-8:] != bytes((223, 225, 238, 242, 14, 18, 31, 33)):
        raise AssertionError("unexpected knight displacement table")

    rng = random.Random(0x192)
    cases = 0
    valid_squares = [s for s in range(128) if not (s & 0x88)]
    for source in valid_squares:
        board = make_board(rng)
        expected = oracle(board, source)
        actual = emulate(code, board, source, mode)
        if actual != expected:
            raise AssertionError(f"square {source:#04x}: expected {expected}, got {actual}")
        cases += 1
    for n in range(1000):
        source = rng.choice(valid_squares)
        board = make_board(rng)
        expected = oracle(board, source)
        actual = emulate(code, board, source, mode)
        if actual != expected:
            raise AssertionError(f"random {n}, square {source:#04x}: expected {expected}, got {actual}")
        cases += 1
    print(f"8086 knight generator {mode}: PASS ({cases} board cases, {len(code)} bytes)")


if __name__ == "__main__":
    main()
