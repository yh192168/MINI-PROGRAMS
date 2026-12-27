#!/usr/bin/env python3
"""Independent Unicorn oracle tests for compact 8086 knight generators."""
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
SIZES = {"standard": 35, "preloaded": 27, "border": 31, "border-preloaded": 23, "fallthrough": 22}


def oracle(board: bytes, source: int) -> list[int]:
    result = []
    for delta in DELTAS:
        target = source + delta
        if 0 <= target < 128 and not (target & 0x88) and board[target] != 1:
            result.append(target)
    return result


def make_board(rng: random.Random, padded: bool) -> bytes:
    board = bytearray([1] * (256 if padded else 128))
    for square in range(128):
        if not (square & 0x88):
            board[square] = rng.choice((0, 0, 0, 1, 2))
        elif not padded:
            board[square] = 0xFF
    return bytes(board)


def emulate(code: bytes, board: bytes, source: int, mode: str) -> list[int]:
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

    if mode in ("preloaded", "border-preloaded", "fallthrough"):
        uc.reg_write(UC_X86_REG_BX, BOARD)
        uc.reg_write(UC_X86_REG_SI, LOAD if mode == "fallthrough" else LOAD + len(code) - 8)
        uc.reg_write(UC_X86_REG_CX, 8)
    else:
        uc.reg_write(UC_X86_REG_BX, 0xA55A)
        uc.reg_write(UC_X86_REG_SI, 0x4321)
        uc.reg_write(UC_X86_REG_CX, 0xBEEF)

    if mode == "fallthrough":
        uc.reg_write(UC_X86_REG_IP, LOAD + 8)
        stop_address = LOAD + len(code)
    else:
        uc.mem_write(0xFEFE, RETURN.to_bytes(2, "little"))
        uc.reg_write(UC_X86_REG_IP, LOAD)
        stop_address = RETURN
    reached_return = []

    def on_code(machine, address, size, _data):
        if address == stop_address:
            reached_return.append(True)
            machine.emu_stop()

    uc.hook_add(UC_HOOK_CODE, on_code)
    begin_address = LOAD + 8 if mode == "fallthrough" else LOAD
    uc.emu_start(begin_address, MEMORY - 1, timeout=1_000_000, count=1000)
    if not reached_return:
        raise AssertionError("generator did not reach the caller continuation")

    end = uc.reg_read(UC_X86_REG_DI)
    count = end - OUT
    if count > 8:
        raise AssertionError(f"too many moves emitted: {count}")
    if uc.reg_read(UC_X86_REG_CX) != 0:
        raise AssertionError("loop counter was not exhausted")
    return list(bytes(uc.mem_read(OUT, count)))


def main() -> None:
    if len(sys.argv) != 3 or sys.argv[2] not in SIZES:
        raise SystemExit("usage: knight_moves_test.py EXECUTABLE standard|preloaded|border|border-preloaded")
    path, mode = sys.argv[1:]
    code = Path(path).read_bytes()
    expected_size = SIZES[mode]
    if len(code) != expected_size:
        raise AssertionError(f"expected {expected_size}-byte candidate, got {len(code)}")
    table = code[:8] if mode == "fallthrough" else code[-8:]
    if table != bytes((223, 225, 238, 242, 14, 18, 31, 33)):
        raise AssertionError("unexpected knight displacement table")

    padded = mode.startswith("border") or mode == "fallthrough"
    rng = random.Random(0x192)
    cases = 0
    valid_squares = [s for s in range(128) if not (s & 0x88)]
    for source in valid_squares:
        board = make_board(rng, padded)
        expected = oracle(board, source)
        actual = emulate(code, board, source, mode)
        if actual != expected:
            raise AssertionError(f"square {source:#04x}: expected {expected}, got {actual}")
        cases += 1
    for n in range(1000):
        source = rng.choice(valid_squares)
        board = make_board(rng, padded)
        expected = oracle(board, source)
        actual = emulate(code, board, source, mode)
        if actual != expected:
            raise AssertionError(f"random {n}, square {source:#04x}: expected {expected}, got {actual}")
        cases += 1
    print(f"8086 knight generator {mode}: PASS ({cases} board cases, {len(code)} bytes)")


if __name__ == "__main__":
    main()
