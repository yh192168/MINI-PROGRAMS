#!/usr/bin/env python3
"""Independent Unicorn oracle tests for the 36-byte bishop/rook/queen ray kernel."""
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
BISHOP = (-17, -15, 15, 17)
ROOK = (-16, -1, 1, 16)
PROFILES = {
    "bishop": (28, BISHOP),
    "rook": (32, ROOK),
    "queen": (28, BISHOP + ROOK),
}


def oracle(board: bytes, source: int, directions: tuple[int, ...]) -> list[int]:
    result = []
    for delta in directions:
        target = source + delta
        while 0 <= target < 128 and not (target & 0x88):
            occupant = board[target]
            if occupant == 1:
                break
            result.append(target)
            if occupant != 0:
                break
            target += delta
    return result


def make_board(rng: random.Random) -> bytes:
    board = bytearray([1] * 256)
    for square in range(128):
        if not (square & 0x88):
            board[square] = rng.choice((0, 0, 0, 1, 2))
    return bytes(board)


def emulate(code: bytes, board: bytes, source: int, table_offset: int, count: int) -> list[int]:
    if len(board) != 256:
        raise ValueError("sentinel board must be exactly 256 bytes")
    uc = Uc(UC_ARCH_X86, UC_MODE_16)
    uc.mem_map(0, MEMORY)
    uc.mem_write(LOAD, code)
    uc.mem_write(BOARD, board)
    uc.mem_write(0xFEFE, RETURN.to_bytes(2, "little"))
    uc.reg_write(UC_X86_REG_DS, 0)
    uc.reg_write(UC_X86_REG_ES, 0)
    uc.reg_write(UC_X86_REG_BP, source)
    uc.reg_write(UC_X86_REG_BX, BOARD)
    uc.reg_write(UC_X86_REG_SI, LOAD + table_offset)
    uc.reg_write(UC_X86_REG_CX, count)
    uc.reg_write(UC_X86_REG_DI, OUT)
    uc.reg_write(UC_X86_REG_SP, 0xFEFE)
    uc.reg_write(UC_X86_REG_EFLAGS, 0)
    uc.reg_write(UC_X86_REG_IP, LOAD)
    returned = []

    def on_code(machine, address, size, _data):
        if address == RETURN:
            returned.append(True)
            machine.emu_stop()

    uc.hook_add(UC_HOOK_CODE, on_code)
    uc.emu_start(LOAD, MEMORY - 1, timeout=1_000_000, count=10000)
    if not returned:
        raise AssertionError("ray generator did not return")
    output_count = uc.reg_read(UC_X86_REG_DI) - OUT
    if output_count < 0 or output_count > 27:
        raise AssertionError(f"invalid output length: {output_count}")
    if uc.reg_read(UC_X86_REG_CX) != 0:
        raise AssertionError("direction counter was not exhausted")
    return list(bytes(uc.mem_read(OUT, output_count)))


def main() -> None:
    if len(sys.argv) != 2:
        raise SystemExit("usage: ray_moves_test.py EXECUTABLE")
    code = Path(sys.argv[1]).read_bytes()
    if len(code) != 36:
        raise AssertionError(f"expected 36-byte image, got {len(code)}")
    if code[28:32] != bytes((239, 241, 15, 17)):
        raise AssertionError("bishop table mismatch")
    if code[32:36] != bytes((240, 255, 1, 16)):
        raise AssertionError("rook table mismatch")

    rng = random.Random(0x192)
    cases = 0
    valid_squares = [square for square in range(128) if not (square & 0x88)]
    for name, (table_offset, directions) in PROFILES.items():
        for source in valid_squares:
            board = make_board(rng)
            expected = oracle(board, source, directions)
            actual = emulate(code, board, source, table_offset, len(directions))
            if actual != expected:
                raise AssertionError(f"{name} square {source:#04x}: expected {expected}, got {actual}")
            cases += 1
        for n in range(1000):
            source = rng.choice(valid_squares)
            board = make_board(rng)
            expected = oracle(board, source, directions)
            actual = emulate(code, board, source, table_offset, len(directions))
            if actual != expected:
                raise AssertionError(f"{name} random {n}, square {source:#04x}: expected {expected}, got {actual}")
            cases += 1
    print(f"8086 bishop/rook/queen ray kernel: PASS ({cases} cases, {len(code)} bytes)")


if __name__ == "__main__":
    main()
