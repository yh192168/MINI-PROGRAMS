#!/usr/bin/env python3
"""Independent Unicorn tests for the 87-byte 8086 pseudo-legal movegen bundle."""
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

KNIGHT = (-33, -31, -18, -14, 14, 18, 31, 33)
KING_RAY = (-17, -15, 15, 17, -16, -1, 1, 16)
BISHOP = KING_RAY[:4]
ROOK = KING_RAY[4:]
QUEEN = BISHOP + ROOK
PAWN_WHITE = ((16, 0), (15, 2), (17, 2))
PAWN_BLACK = ((-16, 0), (-17, 2), (-15, 2))

PROFILES = {
    "knight": (0, 59, 8, "leaper", KNIGHT),
    "king": (0, 67, 8, "leaper", KING_RAY),
    "bishop": (15, 67, 4, "ray", BISHOP),
    "rook": (15, 71, 4, "ray", ROOK),
    "queen": (15, 67, 8, "ray", QUEEN),
    "pawn-white": (43, 75, 3, "pawn", PAWN_WHITE),
    "pawn-black": (43, 81, 3, "pawn", PAWN_BLACK),
}


def make_board(rng: random.Random) -> bytes:
    board = bytearray([1] * 256)
    for square in range(128):
        if not (square & 0x88):
            board[square] = rng.choice((0, 0, 0, 1, 2))
    return bytes(board)


def valid(square: int) -> bool:
    return 0 <= square < 128 and not (square & 0x88)


def oracle(board: bytes, source: int, kind: str, data) -> list[int]:
    result = []
    if kind == "leaper":
        for delta in data:
            target = source + delta
            if valid(target) and board[target] != 1:
                result.append(target)
        return result

    if kind == "ray":
        for delta in data:
            target = source + delta
            while valid(target):
                occupant = board[target]
                if occupant == 1:
                    break
                result.append(target)
                if occupant != 0:
                    break
                target += delta
        return result

    if kind == "pawn":
        for delta, required in data:
            target = source + delta
            if valid(target) and board[target] == required:
                result.append(target)
        return result

    raise ValueError(f"unknown move class {kind}")


def emulate(code: bytes, board: bytes, source: int, profile) -> list[int]:
    entry, table_offset, direction_count, _kind, _data = profile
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
    uc.reg_write(UC_X86_REG_IP, LOAD + entry)
    returned = []

    def on_code(machine, address, size, _data):
        if address == RETURN:
            returned.append(True)
            machine.emu_stop()

    uc.hook_add(UC_HOOK_CODE, on_code)
    uc.emu_start(LOAD + entry, MEMORY - 1, timeout=1_000_000, count=10000)
    if not returned:
        raise AssertionError("movegen kernel did not return")

    output_count = uc.reg_read(UC_X86_REG_DI) - OUT
    if output_count < 0 or output_count > 27:
        raise AssertionError(f"invalid output length: {output_count}")
    if uc.reg_read(UC_X86_REG_CX) != 0:
        raise AssertionError("direction counter was not exhausted")
    return list(bytes(uc.mem_read(OUT, output_count)))


def main() -> None:
    if len(sys.argv) != 2:
        raise SystemExit("usage: movegen_bundle_test.py EXECUTABLE")
    code = Path(sys.argv[1]).read_bytes()
    if len(code) != 87:
        raise AssertionError(f"expected 87-byte bundle, got {len(code)}")

    # Verify exact table positions and contents, not merely behavior.
    if code[59:67] != bytes((223, 225, 238, 242, 14, 18, 31, 33)):
        raise AssertionError("knight table mismatch")
    if code[67:75] != bytes((239, 241, 15, 17, 240, 255, 1, 16)):
        raise AssertionError("shared king/slider table mismatch")
    if code[75:81] != bytes((16, 0, 15, 2, 17, 2)):
        raise AssertionError("white pawn table mismatch")
    if code[81:87] != bytes((240, 0, 239, 2, 241, 2)):
        raise AssertionError("black pawn table mismatch")

    rng = random.Random(0x192)
    valid_squares = [square for square in range(128) if valid(square)]
    cases = 0
    for name, profile in PROFILES.items():
        _entry, _table_offset, _count, kind, data = profile
        for source in valid_squares:
            board = make_board(rng)
            expected = oracle(board, source, kind, data)
            actual = emulate(code, board, source, profile)
            if actual != expected:
                raise AssertionError(f"{name} square {source:#04x}: expected {expected}, got {actual}")
            cases += 1
        for n in range(1000):
            source = rng.choice(valid_squares)
            board = make_board(rng)
            expected = oracle(board, source, kind, data)
            actual = emulate(code, board, source, profile)
            if actual != expected:
                raise AssertionError(f"{name} random {n}, square {source:#04x}: expected {expected}, got {actual}")
            cases += 1
    print(f"87-byte movegen bundle: PASS ({cases} independent cases, 7 piece profiles)")


if __name__ == "__main__":
    main()
