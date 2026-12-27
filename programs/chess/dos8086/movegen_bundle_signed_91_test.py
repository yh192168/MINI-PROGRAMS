#!/usr/bin/env python3
"""Independent Unicorn tests for the 91-byte signed-board movegen bundle."""
from __future__ import annotations
import random
import sys
from pathlib import Path
from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_CODE
from unicorn.x86_const import (
    UC_X86_REG_BP, UC_X86_REG_BX, UC_X86_REG_CX, UC_X86_REG_DI,
    UC_X86_REG_DS, UC_X86_REG_DX, UC_X86_REG_EFLAGS, UC_X86_REG_ES,
    UC_X86_REG_IP, UC_X86_REG_SI, UC_X86_REG_SP,
)

LOAD = 0x100
BOARD = 0x1000
OUT = 0x2000
RETURN = 0x3000
MEMORY = 0x10000
KNIGHT = (-33, -31, -18, -14, 14, 18, 31, 33)
SLIDER = (-17, -15, 15, 17, -16, -1, 1, 16)
PROFILES = {
    "knight": (0, 72, 8, "leaper", KNIGHT, 1),
    "king": (0, 80, 8, "leaper", SLIDER, 1),
    "bishop": (15, 80, 4, "ray", SLIDER[:4], 1),
    "rook": (15, 84, 4, "ray", SLIDER[4:], 1),
    "queen": (15, 80, 8, "ray", SLIDER, 1),
    "pawn-white": (43, 88, 3, "pawn", (16, 15, 17), 1),
    "pawn-black": (43, 88, 3, "pawn", (16, 15, 17), -1),
}


def signed(byte: int) -> int:
    return byte if byte < 128 else byte - 256


def valid(square: int) -> bool:
    return 0 <= square < 128 and not (square & 0x88)


def make_board(rng: random.Random) -> bytes:
    board = bytearray([0x80] * 256)
    choices = (0, 0, 0, -1, -2, -3, -4, -5, -6, 1, 2, 3, 4, 5, 6)
    for square in range(128):
        if not (square & 0x88):
            board[square] = rng.choice(choices) & 0xFF
    return bytes(board)


def oracle(board: bytes, source: int, kind: str, data, side: int) -> list[int]:
    result = []
    if kind == "leaper":
        for delta in data:
            target = source + delta
            if valid(target) and signed(board[target]) >= 0:
                result.append(target)
        return result

    if kind == "ray":
        for delta in data:
            target = source + delta
            while valid(target):
                occupant = signed(board[target])
                if occupant < 0:
                    break
                result.append(target)
                if occupant != 0:
                    break
                target += delta
        return result

    if kind == "pawn":
        forward = source + side * data[0]
        if valid(forward) and signed(board[forward]) == 0:
            result.append(forward)
        for delta in data[1:]:
            target = source + side * delta
            if valid(target) and signed(board[target]) > 0:
                result.append(target)
        return result

    raise ValueError(kind)


def emulate(code: bytes, board: bytes, source: int, profile) -> list[int]:
    entry, table_offset, direction_count, kind, data, side = profile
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
    uc.reg_write(UC_X86_REG_CX, direction_count)
    uc.reg_write(UC_X86_REG_DI, OUT)
    uc.reg_write(UC_X86_REG_SP, 0xFEFE)
    uc.reg_write(UC_X86_REG_EFLAGS, 0)
    uc.reg_write(UC_X86_REG_DX, (side & 0xFF) << 8)
    uc.reg_write(UC_X86_REG_IP, LOAD + entry)
    returned = []

    def on_code(machine, address, size, _data):
        if address == RETURN:
            returned.append(True)
            machine.emu_stop()

    uc.hook_add(UC_HOOK_CODE, on_code)
    uc.emu_start(LOAD + entry, MEMORY - 1, timeout=1_000_000, count=10000)
    if not returned:
        raise AssertionError(f"{kind} kernel did not return")
    output_count = uc.reg_read(UC_X86_REG_DI) - OUT
    if output_count < 0 or output_count > 27:
        raise AssertionError(f"invalid output length: {output_count}")
    if uc.reg_read(UC_X86_REG_CX) != 0:
        raise AssertionError("direction counter was not exhausted")
    return list(bytes(uc.mem_read(OUT, output_count)))


def main() -> None:
    if len(sys.argv) != 2:
        raise SystemExit("usage: movegen_bundle_signed_test.py EXECUTABLE")
    code = Path(sys.argv[1]).read_bytes()
    if len(code) != 91:
        raise AssertionError(f"expected 91-byte bundle, got {len(code)}")
    if code[72:80] != bytes((223, 225, 238, 242, 14, 18, 31, 33)):
        raise AssertionError("knight table mismatch")
    if code[80:88] != bytes((239, 241, 15, 17, 240, 255, 1, 16)):
        raise AssertionError("king/slider table mismatch")
    if code[88:91] != bytes((16, 15, 17)):
        raise AssertionError("pawn table mismatch")

    rng = random.Random(0x192)
    cases = 0
    valid_squares = [s for s in range(128) if valid(s)]
    for name, profile in PROFILES.items():
        _entry, _offset, _count, kind, data, side = profile
        for source in valid_squares:
            board = make_board(rng)
            expected = oracle(board, source, kind, data, side)
            actual = emulate(code, board, source, profile)
            if actual != expected:
                raise AssertionError(f"{name} square {source:#04x}: expected {expected}, got {actual}")
            cases += 1
        for n in range(1000):
            source = rng.choice(valid_squares)
            board = make_board(rng)
            expected = oracle(board, source, kind, data, side)
            actual = emulate(code, board, source, profile)
            if actual != expected:
                raise AssertionError(f"{name} random {n}, square {source:#04x}: expected {expected}, got {actual}")
            cases += 1
    print(f"91-byte signed-board movegen bundle: PASS ({cases} cases, 7 piece profiles)")


if __name__ == "__main__":
    main()
