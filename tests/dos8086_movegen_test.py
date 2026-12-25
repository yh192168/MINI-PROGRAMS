#!/usr/bin/env python3
"""Independent 16-bit tests for compact moves and back-rank initialization."""
from __future__ import annotations

from collections import Counter
from pathlib import Path
import random
import sys

from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_INTR, UC_HOOK_CODE
from unicorn.x86_const import (
    UC_X86_REG_CS, UC_X86_REG_DS, UC_X86_REG_ES,
    UC_X86_REG_SS, UC_X86_REG_SP, UC_X86_REG_IP, UC_X86_REG_CX,
    UC_X86_REG_BP, UC_X86_REG_SI, UC_X86_REG_BX, UC_X86_REG_AX,
)

LOAD = 0x0100
MEMORY_SIZE = 0x10000
BOARD = 0x1000
WIDTH = 11
ROWS = 13
BOARD_BYTES = WIDTH * ROWS
STATE = BOARD + BOARD_BYTES
MOVES = 0x1200
SENTINEL = 0x80
BACK = [45, 11, 14, 22, 20, 22, 14, 11, 45]
CODE_KIND = {27: 1, 45: 2, 11: 3, 14: 4, 22: 5, 33: 6, 42: 7, 20: 8, 29: 9, 38: 10}


def empty_board() -> bytearray:
    b = bytearray([SENTINEL] * BOARD_BYTES)
    for row in range(2, 11):
        for col in range(1, 10):
            b[row * WIDTH + col] = 0
    return b


def start_position() -> bytearray:
    b = empty_board()
    b[2 * WIDTH + 1:2 * WIDTH + 10] = bytes(BACK)
    b[3 * WIDTH + 2] = 42
    b[3 * WIDTH + 8] = 33
    b[4 * WIDTH + 1:4 * WIDTH + 10] = bytes([27] * 9)
    b[8 * WIDTH + 1:8 * WIDTH + 10] = bytes([155] * 9)
    b[9 * WIDTH + 2] = 161
    b[9 * WIDTH + 8] = 170
    b[10 * WIDTH + 1:10 * WIDTH + 10] = bytes(p | 128 for p in BACK)
    return b

def reduced_black_start() -> bytearray:
    # Reduced production encoding: 0x82 is a no-op sentinel, and each Black
    # piece stores its direct direction-list offset in the low seven bits.
    b = bytearray([0x82] * (5 * WIDTH))
    b[1:10] = bytes(9)
    b[12:21] = bytes([144] * 9)
    b[23:32] = bytes(9)
    b[24] = 150
    b[30] = 159
    b[34:43] = bytes([162, 128, 131, 139, 137, 139, 131, 128, 162])
    return b


def compact_code(logical_kind: int) -> int:
    # Store the direction-list offset+11 directly in the piece byte.
    # Promoted minors share Gold's movement code; full engines retain identity separately.
    if logical_kind in (9, 10, 11, 12):
        return 22
    return {1: 27, 2: 45, 3: 11, 4: 14, 5: 22, 6: 33, 7: 42, 8: 20, 13: 29, 14: 38}[logical_kind]


def move_vectors(kind: int, side: int):
    f = 1 if side == 0 else -1
    step = lambda dr, dc: (dr * f, dc, 1)
    ray = lambda dr, dc: (dr * f, dc, 9)
    gold = [
        step(1, -1), step(1, 0), step(1, 1),
        step(0, -1), step(0, 1), step(-1, 0),
    ]
    if kind == 1:
        return [step(1, 0)]
    if kind == 2:
        return [ray(1, 0)]
    if kind == 3:
        return [step(2, -1), step(2, 1)]
    if kind == 4:
        return [step(1, -1), step(1, 0), step(1, 1),
                step(-1, -1), step(-1, 1)]
    if kind == 5:
        return gold
    if kind == 6:
        return [ray(-1, -1), ray(-1, 1), ray(1, -1), ray(1, 1)]
    if kind == 7:
        return [ray(-1, 0), ray(0, -1), ray(0, 1), ray(1, 0)]
    if kind == 8:
        return [step(dr, dc) for dr in (-1, 0, 1)
                for dc in (-1, 0, 1) if (dr, dc) != (0, 0)]
    if kind == 9:
        return ([ray(-1, -1), ray(-1, 1), ray(1, -1), ray(1, 1)]
                + [step(-1, 0), step(0, -1), step(0, 1), step(1, 0)])
    if kind == 10:
        return ([ray(-1, 0), ray(0, -1), ray(0, 1), ray(1, 0)]
                + [step(-1, -1), step(-1, 1), step(1, -1), step(1, 1)])
    raise AssertionError(f"invalid piece kind {kind}")


def expected_moves(board: bytearray, side: int):
    out = []
    for row in range(2, 11):
        for col in range(1, 10):
            src = row * WIDTH + col
            piece = board[src]
            if piece in (0, SENTINEL) or ((piece >> 7) & 1) != side:
                continue
            code = piece & 0x3F
            kind = CODE_KIND[code]
            for dr, dc, limit in move_vectors(kind, side):
                rr, cc = row, col
                for _ in range(limit):
                    rr += dr
                    cc += dc
                    dst = rr * WIDTH + cc
                    occupant = board[dst]
                    if occupant == SENTINEL:
                        break
                    if occupant:
                        if ((occupant >> 7) & 1) != side:
                            out.append((src, dst))
                        break
                    out.append((src, dst))
    return out


def run_program(program: bytes, board: bytearray | None, side: int):
    if len(program) >= BOARD - LOAD:
        raise SystemExit("COM image overlaps the reserved board workspace")
    emu = Uc(UC_ARCH_X86, UC_MODE_16)
    emu.mem_map(0, MEMORY_SIZE)
    emu.mem_write(LOAD, program)
    # DOS does not promise zero-filled memory after the COM image.
    # This catches out-of-range table reads masked by a zeroed emulator.
    tail = LOAD + len(program)
    if tail < BOARD:
        emu.mem_write(tail, bytes([0xA5]) * (BOARD - tail))
    if board is None:
        emu.mem_write(STATE, bytes([0xA5]) * 15)
    emu.mem_write(0, b"\xcd\x20")
    emu.mem_write(0xFFFE, b"\x00\x00")
    for reg in (UC_X86_REG_CS, UC_X86_REG_DS, UC_X86_REG_ES, UC_X86_REG_SS):
        emu.reg_write(reg, 0)
    emu.reg_write(UC_X86_REG_SP, 0xFFFE)
    emu.reg_write(UC_X86_REG_CX, 0)  # COM startup invariant used by CL-only scan setup
    emu.reg_write(UC_X86_REG_IP, LOAD)
    if board is not None:
        emu.mem_write(BOARD, bytes(board))
        emu.mem_write(STATE, bytes(14) + bytes([side << 7]))
    exits = []
    trace = []

    def trace_code(machine, address, size, _user_data):
        if board is None:
            trace.append((
                address,
                bytes(machine.mem_read(address, size)).hex(),
                machine.reg_read(UC_X86_REG_AX),
                machine.reg_read(UC_X86_REG_BX),
                machine.reg_read(UC_X86_REG_BP),
                machine.reg_read(UC_X86_REG_SI),
                machine.reg_read(UC_X86_REG_CX),
                machine.reg_read(UC_X86_REG_SP),
            ))
            if len(trace) > 40:
                trace.pop(0)

    emu.hook_add(UC_HOOK_CODE, trace_code)

    def on_interrupt(machine, interrupt_number, _user_data):
        exits.append(interrupt_number)
        if interrupt_number == 0x20:
            machine.emu_stop()
        else:
            raise RuntimeError(f"unexpected interrupt {interrupt_number:#x}")

    emu.hook_add(UC_HOOK_INTR, on_interrupt)
    emu.emu_start(LOAD, MEMORY_SIZE, timeout=1_000_000, count=200_000)
    if exits != [0x20]:
        regs = {
            "IP": emu.reg_read(UC_X86_REG_IP),
            "SP": emu.reg_read(UC_X86_REG_SP),
            "AX": emu.reg_read(UC_X86_REG_AX),
            "BX": emu.reg_read(UC_X86_REG_BX),
            "BP": emu.reg_read(UC_X86_REG_BP),
            "SI": emu.reg_read(UC_X86_REG_SI),
            "CX": emu.reg_read(UC_X86_REG_CX),
        }
        raise AssertionError(f"COM did not return: exits={exits!r}, regs={regs!r}; trace={trace!r}")
    raw = bytes(emu.mem_read(MOVES, 1024))
    generated = []
    for i in range(0, len(raw) - 1, 2):
        pair = (raw[i], raw[i + 1])
        if pair == (0, 0):
            break
        generated.append(pair)
    else:
        raise AssertionError("move list has no zero-pair terminator")
    return emu, generated


def check_case(program: bytes, board: bytearray, side: int, label: str):
    _emu, actual = run_program(program, board, side)
    expected = expected_moves(board, side)
    if Counter(actual) != Counter(expected):
        missing = list((Counter(expected) - Counter(actual)).elements())[:12]
        extra = list((Counter(actual) - Counter(expected)).elements())[:12]
        raise AssertionError(f"{label}: missing={missing}, extra={extra}")
    return len(actual)


def main(full_path: str, test_path: str):
    full_program = Path(full_path).read_bytes()
    test_program = Path(test_path).read_bytes()

    # Full COM: initialize the standard position, then generate Black's moves (side 1).
    emu, actual = run_program(full_program, None, 0)
    state = bytes(emu.mem_read(STATE, 15))
    raw_board = bytes(emu.mem_read(BOARD, 5 * WIDTH))
    pointer_checks = []
    for code in sorted(set(raw_board) - {0}):
        pointer_checks.append((code, bytes(emu.mem_read(0x100 + code, 1))[0]))
    print("absolute piece pointers:", pointer_checks)
    if state != bytes([0xA5]) * 15:
        raise AssertionError("specialized initializer must leave unused state RAM untouched")

    # Compare against the full standard starting position. The executable
    # stores only the region that can affect Black's initial moves.
    expected = expected_moves(start_position(), 1)
    actual_full = [(src + 7 * WIDTH, dst + 7 * WIDTH) for src, dst in actual]
    if Counter(actual_full) != Counter(expected) or len(actual_full) != 30:
        missing = list((Counter(expected) - Counter(actual_full)).elements())[:12]
        extra = list((Counter(actual_full) - Counter(expected)).elements())[:12]
        raise AssertionError(
            f"start position: generated {len(actual_full)}, expected {len(expected)}; "
            f"missing={missing}, extra={extra}"
        )

    cases = 0
    # Every piece kind and promotion class in both orientations, from open space.
    for side in (0, 1):
        for kind in range(1, 15):
            b = empty_board()
            encoded = compact_code(kind)
            b[6 * WIDTH + 5] = encoded | (side << 7)
            check_case(test_program, b, side, f"piece={kind} (code {encoded}), side={side}")
            cases += 1

    # Mixed position: friendly blockers, enemy capture, sliders and jumpers.
    b = empty_board()
    b[6 * WIDTH + 5] = 42      # White rook
    b[6 * WIDTH + 7] = 27      # Friendly pawn blocker
    b[6 * WIDTH + 3] = 155     # Black pawn: capturable, then ray stops
    b[4 * WIDTH + 5] = 33      # White bishop
    b[8 * WIDTH + 5] = 161     # Black bishop
    b[5 * WIDTH + 4] = 11      # White knight
    check_case(test_program, b, 0, "mixed blockers and captures")
    cases += 1

    # Deterministic random boards compare against a separately written model.
    rng = random.Random(0x192)
    for n in range(40):
        b = empty_board()
        for _ in range(rng.randrange(8, 42)):
            row = rng.randrange(2, 11)
            col = rng.randrange(1, 10)
            kind = compact_code(rng.randrange(1, 15))
            side = rng.randrange(2)
            b[row * WIDTH + col] = kind | (side << 7)
        side = n & 1
        check_case(test_program, b, side, f"random-{n}")
        cases += 1

    print(
        f"DOS 8086 move generator passed: full COM {len(full_program)} bytes; "
        f"start position 30 moves; {cases} independent board cases"
    )


if __name__ == "__main__":
    if len(sys.argv) != 3:
        raise SystemExit("usage: dos8086_movegen_test.py FULL.com TEST.com")
    main(sys.argv[1], sys.argv[2])
