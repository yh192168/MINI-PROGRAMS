#!/usr/bin/env python3
"""Independent 16-bit tests for compact moves and back-rank initialization."""
from __future__ import annotations

from collections import Counter
from pathlib import Path
import random
import sys

from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_INTR
from unicorn.x86_const import (
    UC_X86_REG_CS, UC_X86_REG_DS, UC_X86_REG_ES,
    UC_X86_REG_SS, UC_X86_REG_SP, UC_X86_REG_IP, UC_X86_REG_CX, UC_X86_REG_DI,
)

LOAD = 0x0100
MEMORY_SIZE = 0x10000
BOARD = 0x1000
WIDTH = 10
ROWS = 11
BOARD_BYTES = WIDTH * ROWS
STATE = BOARD + BOARD_BYTES
MOVES = 0x1200
SENTINEL = 0x80
BACK = [45, 11, 14, 22, 20, 22, 14, 11, 45]
CODE_KIND = {27: 1, 45: 2, 11: 3, 14: 4, 22: 5, 33: 6, 42: 7, 20: 8, 29: 9, 38: 10}


def empty_board() -> bytearray:
    b = bytearray([SENTINEL] * BOARD_BYTES)
    for row in range(1, 10):
        for col in range(1, 10):
            b[row * WIDTH + col] = 0
    return b


def start_position() -> bytearray:
    # Canonical full starting board for the independent move oracle.
    b = empty_board()
    b[1 * WIDTH + 1:1 * WIDTH + 10] = bytes(BACK)
    b[2 * WIDTH + 2] = 42
    b[2 * WIDTH + 8] = 33
    b[3 * WIDTH + 1:3 * WIDTH + 10] = bytes([27] * 9)
    b[7 * WIDTH + 1:7 * WIDTH + 10] = bytes([155] * 9)
    b[8 * WIDTH + 2] = 161
    b[8 * WIDTH + 8] = 170
    b[9 * WIDTH + 1:9 * WIDTH + 10] = bytes(p | 128 for p in BACK)
    return b


def sparse_start_position() -> bytearray:
    # Compact Black-only representation; immobile pieces are kept as blockers.
    b = bytearray([SENTINEL] * BOARD_BYTES)
    b[61:90] = bytes(29)
    b[7 * WIDTH + 1:7 * WIDTH + 10] = bytes([141] * 9)
    b[8 * WIDTH + 2] = SENTINEL  # Omitted Bishop still blocks the Rook ray.
    b[8 * WIDTH + 8] = 143
    b[9 * WIDTH + 1:9 * WIDTH + 10] = bytes([141, 128, 139, 139, 139, 139, 139, 128, 141])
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
    for row in range(1, 10):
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


def expected_destination_stream(board: bytearray, side: int):
    """Expected destinations in the specialized COM's per-piece direction order."""
    moves = expected_moves(board, side)
    stream = []
    i = 0
    while i < len(moves):
        src = moves[i][0]
        group = []
        while i < len(moves) and moves[i][0] == src:
            group.append(moves[i][1])
            i += 1
        piece_kind = CODE_KIND[board[src] & 0x3F]
        if side == 1 and piece_kind in (4, 5, 8):
            col = src % WIDTH
            rank = {col - 1: 0, col + 1: 1, col: 2}
            group.sort(key=lambda dst: rank[dst % WIDTH])
        stream.extend(group)
    return stream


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

    def on_interrupt(machine, interrupt_number, _user_data):
        exits.append(interrupt_number)
        if interrupt_number == 0x20:
            machine.emu_stop()
        else:
            raise RuntimeError(f"unexpected interrupt {interrupt_number:#x}")

    emu.hook_add(UC_HOOK_INTR, on_interrupt)
    emu.emu_start(LOAD, MEMORY_SIZE, timeout=1_000_000, count=200_000)
    if exits != [0x20]:
        raise AssertionError(f"COM program did not return to DOS: {exits!r}")
    output_start = BOARD + 100 if board is None else MOVES
    end_ptr = emu.reg_read(UC_X86_REG_DI)
    if end_ptr < output_start or end_ptr > output_start + 1024:
        raise AssertionError(f"invalid move-list end pointer: DI={end_ptr:#06x}")
    raw = bytes(emu.mem_read(output_start, end_ptr - output_start))
    if board is None:
        generated = list(raw)  # Full-COM stream: one destination byte per move.
    else:
        if len(raw) & 1:
            raise AssertionError("generic move-pair output has odd byte length")
        generated = [
            (raw[i], raw[i + 1])
            for i in range(0, len(raw), 2)
        ]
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

    # Full COM: initialize only the Black pieces needed for the standard-start move list.
    initial_board = start_position()
    emu, actual = run_program(full_program, None, 0)
    board_after = bytearray(emu.mem_read(BOARD, 100))
    end_index = emu.reg_read(UC_X86_REG_DI) - BOARD
    expected_sparse = sparse_start_position()
    if end_index != 130:
        raise AssertionError(f"unexpected destination-stream end pointer: {end_index}")
    if board_after != expected_sparse[:100]:
        differences = [
            (i, board_after[i], expected_sparse[i])
            for i in range(100)
            if board_after[i] != expected_sparse[i]
        ][:20]
        raise AssertionError(
            f"8086 sparse initializer mismatch at (offset, actual, expected): {differences}"
        )
    expected_destinations = expected_destination_stream(initial_board, 1)
    if actual != expected_destinations or len(actual) != 30:
        raise AssertionError(
            f"start position destination stream mismatch: "
            f"generated={actual}, expected={expected_destinations}"
        )

    cases = 0
    # Every piece kind and promotion class in both orientations, from open space.
    for side in (0, 1):
        for kind in range(1, 15):
            b = empty_board()
            encoded = compact_code(kind)
            b[5 * WIDTH + 4] = encoded | (side << 7)
            check_case(test_program, b, side, f"piece={kind} (code {encoded}), side={side}")
            cases += 1

    # Mixed position: friendly blockers, enemy capture, sliders and jumpers.
    b = empty_board()
    b[5 * WIDTH + 5] = 42      # White rook
    b[5 * WIDTH + 7] = 27      # Friendly pawn blocker
    b[5 * WIDTH + 3] = 155     # Black pawn: capturable, then ray stops
    b[3 * WIDTH + 5] = 33      # White bishop
    b[7 * WIDTH + 5] = 161     # Black bishop
    b[4 * WIDTH + 4] = 11      # White knight
    check_case(test_program, b, 0, "mixed blockers and captures")
    cases += 1

    # Deterministic random boards compare against a separately written model.
    rng = random.Random(0x192)
    safe_squares = [
        (row, col)
        for row in range(2, 9)
        for col in range(2, 9)
        if abs(row) != abs(col)
        and abs(row) != abs(col - 10)
        and abs(row - 10) != abs(col)
        and abs(row - 10) != abs(col - 10)
    ]
    for n in range(40):
        b = empty_board()
        for _ in range(rng.randrange(8, 42)):
            row, col = rng.choice(safe_squares)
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
