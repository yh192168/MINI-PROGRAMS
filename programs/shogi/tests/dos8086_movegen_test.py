#!/usr/bin/env python3
"""Independent 16-bit emulation tests for the DOS COM pseudo-legal generator."""
from __future__ import annotations

from collections import Counter
from pathlib import Path
import random
import sys

from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_INTR
from unicorn.x86_const import (
    UC_X86_REG_CS, UC_X86_REG_DS, UC_X86_REG_ES,
    UC_X86_REG_SS, UC_X86_REG_SP, UC_X86_REG_IP,
    UC_X86_REG_CX, UC_X86_REG_SI, UC_X86_REG_DI, UC_X86_REG_EFLAGS,
)

LOAD = 0x0100
MEMORY_SIZE = 0x10000
BOARD = 0x1000
WIDTH = 10
ROWS = 13
BOARD_BYTES = WIDTH * ROWS
STATE = BOARD + BOARD_BYTES
PIECE_LIST = 0x1100
MOVES = 0x1200
DIRECTION_TABLE_ADDRESS = 0xE000
SENTINEL = 0x0F
BACK = [2, 3, 4, 5, 8, 5, 4, 3, 2]


def empty_board() -> bytearray:
    b = bytearray([SENTINEL] * BOARD_BYTES)
    for row in range(2, 11):
        for col in range(0, 9):
            b[row * WIDTH + col] = 0
    return b


def start_position() -> bytearray:
    b = empty_board()
    b[2 * WIDTH:2 * WIDTH + 9] = bytes(p | 128 for p in BACK)
    b[3 * WIDTH + 1] = 135
    b[3 * WIDTH + 7] = 134
    b[4 * WIDTH:4 * WIDTH + 9] = bytes([129] * 9)
    b[8 * WIDTH:8 * WIDTH + 9] = bytes([1] * 9)
    b[9 * WIDTH + 1] = 6
    b[9 * WIDTH + 7] = 7
    b[10 * WIDTH:10 * WIDTH + 9] = bytes(BACK)
    return b


def move_vectors(kind: int, side: int):
    f = 1 if side else -1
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
    if kind in (5, 9, 10, 11, 12):
        return gold
    if kind == 6:
        return [ray(-1, -1), ray(-1, 1), ray(1, -1), ray(1, 1)]
    if kind == 7:
        return [ray(-1, 0), ray(0, -1), ray(0, 1), ray(1, 0)]
    if kind == 8:
        return [step(dr, dc) for dr in (-1, 0, 1)
                for dc in (-1, 0, 1) if (dr, dc) != (0, 0)]
    if kind == 13:
        return ([ray(-1, -1), ray(-1, 1), ray(1, -1), ray(1, 1)]
                + [step(-1, 0), step(0, -1), step(0, 1), step(1, 0)])
    if kind == 14:
        return ([ray(-1, 0), ray(0, -1), ray(0, 1), ray(1, 0)]
                + [step(-1, -1), step(-1, 1), step(1, -1), step(1, 1)])
    raise AssertionError(f"invalid piece kind {kind}")


def expected_moves(board: bytearray, side: int):
    out = []
    for row in range(2, 11):
        for col in range(0, 9):
            src = row * WIDTH + col
            piece = board[src]
            if piece in (0, SENTINEL) or ((piece >> 7) & 1) != side:
                continue
            kind = piece & 15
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


def normalize_constant_position(board: bytearray, side: int) -> bytearray:
    """Normalize side-to-move ownership into one tag per cell class."""
    result = bytearray(BOARD_BYTES)
    for row in range(ROWS):
        source_row = ROWS - 1 - row if side else row
        for col in range(WIDTH):
            value = board[source_row * WIDTH + col]
            if value == SENTINEL:
                result[row * WIDTH + col] = 0x80
            elif value == 0:
                result[row * WIDTH + col] = 0x81
            elif ((value >> 7) & 1) == side:
                result[row * WIDTH + col] = 0x80
            else:
                result[row * WIDTH + col] = 0x00
    return result


def normalize_position(board: bytearray, side: int, border_tag: int = SENTINEL) -> bytearray:
    """Normalize own pieces to positive/Black-forward coordinates."""
    result = bytearray(BOARD_BYTES)
    for row in range(ROWS):
        source_row = ROWS - 1 - row if side else row
        for col in range(WIDTH):
            value = board[source_row * WIDTH + col]
            if value == SENTINEL:
                result[row * WIDTH + col] = border_tag
                continue
            if value == 0:
                result[row * WIDTH + col] = 0
                continue
            kind = value & 0x7F
            is_own = (value & 0x80) == (side << 7)
            result[row * WIDTH + col] = kind if is_own else kind | 0x80
    return result


def denormalize_index(index: int, side: int) -> int:
    if not side:
        return index
    row, col = divmod(index, WIDTH)
    return (ROWS - 1 - row) * WIDTH + col


def direction_table_bytes() -> bytes:
    return bytes((
        0x76, 0x00, 0xF6, 0x00, 0x6B, 0x6D, 0x00,
        0x75, 0x76, 0x77, 0x09, 0x0B, 0x00, 0x09, 0x0B,
        0x75, 0x76, 0x77, 0x7F, 0x01, 0x0A, 0x00,
        0x76, 0x7F, 0x01, 0x0A,
        0xF5, 0xF7, 0x89, 0x8B, 0x00,
        0x75, 0x77, 0x09, 0x0B,
        0xF6, 0xFF, 0x81, 0x8A, 0x00,
    ))


def predecoded_piece_list(program: bytes, board: bytearray, biased_source: bool = False, external_direction_table: bool = False, constant_tags: bool = False, side: int = 0) -> bytes:
    """Build [source address, direction-table pointer] records for normalized own pieces."""
    table = direction_table_bytes()
    offset = (DIRECTION_TABLE_ADDRESS - LOAD) if external_direction_table else program.find(table)
    if offset < 0:
        raise AssertionError("direction table signature not found in predecoded COM")
    # Offsets from the direction-table start for piece kinds 1..14.
    direction_offsets = (0, 2, 4, 7, 15, 26, 35, 13, 15, 15, 15, 15, 22, 31)
    records = bytearray()
    for index, piece in enumerate(board):
        if constant_tags:
            if piece in (0, SENTINEL) or ((piece >> 7) & 1) != side:
                continue
            row, col = divmod(index, WIDTH)
            normalized_index = (ROWS - 1 - row) * WIDTH + col if side else index
            kind = piece & 15
            source_index = normalized_index
        else:
            if not 1 <= piece <= 14:
                continue
            kind = piece & 15
            source_index = index
        source = BOARD + source_index - (1 if biased_source else 0)
        directions = LOAD + offset + direction_offsets[kind - 1]
        records += source.to_bytes(2, "little")
        records += directions.to_bytes(2, "little")
    records += b"\xff\xff" if biased_source else b"\x00\x00"
    return bytes(records)


def run_program(program: bytes, board: bytearray | None, side: int, df_clear: bool = False, piece_list: bytes | None = None, cx_high_zero: bool = False, preloaded_payload: bool = False, external_directions: bool = False):
    if len(program) >= BOARD - LOAD:
        raise SystemExit("COM image overlaps the reserved board workspace")
    emu = Uc(UC_ARCH_X86, UC_MODE_16)
    emu.mem_map(0, MEMORY_SIZE)
    # Poison unused RAM to detect accidental dependencies on zero-filled memory.
    emu.mem_write(0, bytes([0xA5]) * MEMORY_SIZE)
    emu.mem_write(LOAD, program)
    emu.mem_write(0, b"\xcd\x20")
    emu.mem_write(0xFFFE, b"\x00\x00")
    for reg in (UC_X86_REG_CS, UC_X86_REG_DS, UC_X86_REG_ES, UC_X86_REG_SS):
        emu.reg_write(reg, 0)
    emu.reg_write(UC_X86_REG_SP, 0xFFFE)
    # DOS leaves general-purpose registers unspecified; also test a hostile DF=1.
    emu.reg_write(UC_X86_REG_CX, 0x005A if cx_high_zero else 0xA55A)
    emu.reg_write(UC_X86_REG_SI, PIECE_LIST if preloaded_payload else 0x9696)
    emu.reg_write(UC_X86_REG_DI, MOVES if preloaded_payload else 0x6969)
    emu.reg_write(UC_X86_REG_EFLAGS, 0x0002 if df_clear else 0x0400)
    emu.reg_write(UC_X86_REG_IP, LOAD)
    if board is not None:
        emu.mem_write(BOARD, bytes(board))
        emu.mem_write(STATE, bytes(14) + bytes([side << 7]))
    if piece_list is not None:
        emu.mem_write(PIECE_LIST, piece_list)
    if external_directions:
        emu.mem_write(DIRECTION_TABLE_ADDRESS, direction_table_bytes())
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
    if preloaded_payload:
        output_end = emu.reg_read(UC_X86_REG_DI)
        output_size = output_end - MOVES
        if output_size < 0 or output_size > 1024 or output_size % 2:
            raise AssertionError(f"invalid output end pointer: {output_end:#x}")
        raw = bytes(emu.mem_read(MOVES, output_size))
        return emu, [
            (raw[i], raw[i + 1]) for i in range(0, len(raw), 2)
        ]
    raw = bytes(emu.mem_read(MOVES, 1024))
    generated = []
    if board is None:
        # The standard-start COM always emits exactly 30 pairs; its compact
        # output contract intentionally omits the two-byte terminator.
        generated = [(raw[i], raw[i + 1]) for i in range(0, 60, 2)]
    else:
        # TEST_MODE supports arbitrary positions and keeps a zero-pair terminator.
        for i in range(0, len(raw) - 1, 2):
            pair = (raw[i], raw[i + 1])
            if pair == (0, 0):
                break
            generated.append(pair)
        else:
            raise AssertionError("move list has no zero-pair terminator")
    return emu, generated


def check_case(program: bytes, board: bytearray, side: int, label: str, df_clear: bool = False, normalized: bool = False, sparse: bool = False, predecoded: bool = False, cx_high_zero: bool = False, preloaded_payload: bool = False, external_directions: bool = False, border_40: bool = False, constant_tags: bool = False):
    input_board = (normalize_constant_position(board, side) if constant_tags else normalize_position(board, side, 0x40 if border_40 else SENTINEL)) if normalized else board
    piece_list = None
    if sparse:
        entries = [
            (BOARD + index).to_bytes(2, "little")
            for index, value in enumerate(input_board)
            if 1 <= value <= 14
        ]
        piece_list = b"".join(entries) + b"\x00\x00"
    if predecoded or preloaded_payload:
        piece_list = predecoded_piece_list(program, board if constant_tags else input_board, biased_source=preloaded_payload, external_direction_table=external_directions, constant_tags=constant_tags, side=side)
    _emu, actual = run_program(
        program, input_board, 0 if normalized else side, df_clear, piece_list, cx_high_zero, preloaded_payload, external_directions
    )
    if normalized:
        actual = [
            (denormalize_index(src, side), denormalize_index(dst, side))
            for src, dst in actual
        ]
    expected = expected_moves(board, side)
    if Counter(actual) != Counter(expected):
        missing = list((Counter(expected) - Counter(actual)).elements())[:12]
        extra = list((Counter(actual) - Counter(expected)).elements())[:12]
        raise AssertionError(f"{label}: missing={missing}, extra={extra}")
    return len(actual)


def main(full_path: str, test_path: str, df_clear: bool = False, normalized: bool = False, sparse: bool = False, predecoded: bool = False, cx_high_zero: bool = False, preloaded_payload: bool = False, external_directions: bool = False, border_40: bool = False, constant_tags: bool = False):
    full_program = Path(full_path).read_bytes()
    test_program = Path(test_path).read_bytes()

    # Full COM: initialize the standard position, then generate Black's moves.
    emu, actual = run_program(full_program, None, 0, df_clear)
    board = bytearray(emu.mem_read(BOARD, BOARD_BYTES))
    # This fixed-Black standard profile does not read the side-to-move state byte.
    expected = expected_moves(board, 0)
    if Counter(actual) != Counter(expected) or len(actual) != 30:
        missing = list((Counter(expected) - Counter(actual)).elements())
        extra = list((Counter(actual) - Counter(expected)).elements())
        raise AssertionError(
            f"start position: generated {len(actual)}, expected 30; "
            f"missing={missing}, extra={extra}"
        )

    cases = 0
    # Every piece kind and promotion class in both orientations, from open space.
    for side in (0, 1):
        for kind in range(1, 15):
            b = empty_board()
            b[6 * WIDTH + 5] = kind | (side << 7)
            check_case(test_program, b, side, f"piece={kind}, side={side}", df_clear, normalized, sparse, predecoded, cx_high_zero, preloaded_payload, external_directions, border_40, constant_tags)
            cases += 1

    # Mixed position: friendly blockers, enemy capture, sliders and jumpers.
    b = empty_board()
    b[6 * WIDTH + 5] = 7       # Black rook
    b[6 * WIDTH + 7] = 1       # Friendly blocker
    b[6 * WIDTH + 3] = 129      # White pawn: capturable, then ray stops
    b[4 * WIDTH + 5] = 6       # Black bishop
    b[8 * WIDTH + 5] = 134     # White bishop
    b[5 * WIDTH + 4] = 3       # Black knight
    check_case(test_program, b, 0, "mixed blockers and captures", df_clear, normalized, sparse, predecoded, cx_high_zero, preloaded_payload, external_directions, border_40, constant_tags)
    cases += 1

    # Deterministic random boards compare against a separately written model.
    rng = random.Random(0x192)
    for n in range(40):
        b = empty_board()
        for _ in range(rng.randrange(8, 42)):
            row = rng.randrange(2, 11)
            col = rng.randrange(0, 9)
            kind = rng.randrange(1, 15)
            side = rng.randrange(2)
            b[row * WIDTH + col] = kind | (side << 7)
        side = n & 1
        check_case(test_program, b, side, f"random-{n}", df_clear, normalized, sparse, predecoded, cx_high_zero, preloaded_payload, external_directions, border_40, constant_tags)
        cases += 1

    print(
        f"DOS 8086 move generator passed: full COM {len(full_program)} bytes; "
        f"start position 30 moves; {cases} independent board cases"
    )


if __name__ == "__main__":
    modes = {
        "df0": (True, False, False, False, False, False, False, False, False),
        "df0-normalized": (True, True, False, False, False, False, False, False, False),
        "df0-sparse-normalized": (True, True, True, False, False, False, False, False, False),
        "df0-predecoded-normalized": (True, True, False, True, False, False, False, False, False),
        "df0-predecoded-normalized-ch0": (True, True, False, True, True, False, False, False, False),
        "df0-predecoded-register-payload": (True, True, False, True, True, True, False, False, False),
        "df0-predecoded-register-payload-ext": (True, True, False, True, True, True, True, False, False),
        "df0-predecoded-register-payload-ext-border40": (True, True, False, True, True, True, True, True, False),
        "df0-predecoded-constant-tags": (True, True, False, True, True, True, True, False, True),
    }
    if len(sys.argv) not in (3, 4) or (len(sys.argv) == 4 and sys.argv[3] not in modes):
        raise SystemExit("usage: dos8086_movegen_test.py FULL.com TEST.com [df0|df0-normalized|df0-sparse-normalized|df0-predecoded-normalized|df0-predecoded-normalized-ch0|df0-predecoded-register-payload|df0-predecoded-register-payload-ext|df0-predecoded-register-payload-ext-border40|df0-predecoded-constant-tags]")
    df_clear, normalized, sparse, predecoded, cx_high_zero, preloaded_payload, external_directions, border_40, constant_tags = modes[sys.argv[3]] if len(sys.argv) == 4 else (False, False, False, False, False, False, False, False, False)
    main(sys.argv[1], sys.argv[2], df_clear, normalized, sparse, predecoded, cx_high_zero, preloaded_payload, external_directions, border_40, constant_tags)
