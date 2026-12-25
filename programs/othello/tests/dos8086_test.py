#!/usr/bin/env python3
"""8086 DOS COM Othello differential tests using Unicorn."""
from __future__ import annotations

from pathlib import Path
import random
import sys

from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_INTR
from unicorn.x86_const import (
    UC_X86_REG_AX, UC_X86_REG_BX, UC_X86_REG_CX, UC_X86_REG_DX,
    UC_X86_REG_SI, UC_X86_REG_DI, UC_X86_REG_BP,
    UC_X86_REG_CS, UC_X86_REG_DS, UC_X86_REG_ES, UC_X86_REG_SS,
    UC_X86_REG_SP, UC_X86_REG_IP, UC_X86_REG_EFLAGS,
)

LOAD = 0x0100
MEMORY_SIZE = 0x10000
BOARD = 0x1000
RESULT = 0x1200
SENTINEL = 0x0F
DIRECTIONS = [(-1,-1),(-1,0),(-1,1),(0,-1),(0,1),(1,-1),(1,0),(1,1)]


def initial():
    b = ['.'] * 64
    b[27] = b[36] = 'X'
    b[28] = b[35] = 'O'
    return b


def legal(b, side):
    other = 'O' if side == 'X' else 'X'
    out = []
    for q, cell in enumerate(b):
        if cell != '.':
            continue
        r, c = divmod(q, 8)
        for dr, dc in DIRECTIONS:
            y, x = r + dr, c + dc
            seen = False
            while 0 <= y < 8 and 0 <= x < 8 and b[y*8+x] == other:
                seen = True
                y += dr
                x += dc
            if seen and 0 <= y < 8 and 0 <= x < 8 and b[y*8+x] == side:
                out.append(q)
                break
    return out


def play(b, side, q):
    other = 'O' if side == 'X' else 'X'
    b = b[:]
    b[q] = side
    r, c = divmod(q, 8)
    for dr, dc in DIRECTIONS:
        y, x = r + dr, c + dc
        line = []
        while 0 <= y < 8 and 0 <= x < 8 and b[y*8+x] == other:
            line.append(y*8+x)
            y += dr
            x += dc
        if line and 0 <= y < 8 and 0 <= x < 8 and b[y*8+x] == side:
            for q2 in line:
                b[q2] = side
    return b


def mailbox(b, side, signed_encoding=False, negative_opponent=False):
    if negative_opponent:
        raw = bytearray([2] * 100)
    else:
        raw = bytearray(100) if signed_encoding else bytearray([SENTINEL] * 100)
    for r in range(8):
        for c in range(8):
            cell = b[r*8+c]
            if negative_opponent:
                value = 1 if cell == '.' else (0 if cell == side else 0x80)
            elif signed_encoding:
                value = 0 if cell == '.' else (0x80 if cell == side else 1)
            else:
                value = 0 if cell == '.' else (1 if cell == side else 2)
            raw[(r+1)*10+c+1] = value
    return raw


def execute(program, b, side, signed_encoding=False, negative_opponent=False, word_result=False, df_clear=False, preloaded_registers=False, result_in_bx=False, preloaded_direction=False, result_in_di=False, result_in_di_next=False):
    emu = Uc(UC_ARCH_X86, UC_MODE_16)
    emu.mem_map(0, MEMORY_SIZE)
    emu.mem_write(0, bytes([0xA5]) * MEMORY_SIZE)
    emu.mem_write(LOAD, program)
    directions_bytes = bytes((0xF5, 0xF6, 0xF7, 0xFF, 0x01, 0x09, 0x0A, 0x0B))
    direction_offset = program.find(directions_bytes)
    if preloaded_direction and direction_offset < 0:
        raise AssertionError("preloaded direction table signature not found")
    emu.mem_write(0, bytes((0xCD, 0x20)))
    emu.mem_write(0xFFFE, bytes((0x00, 0x00)))
    emu.mem_write(BOARD, bytes(mailbox(b, side, signed_encoding, negative_opponent)))
    for reg in (UC_X86_REG_CS, UC_X86_REG_DS, UC_X86_REG_ES, UC_X86_REG_SS):
        emu.reg_write(reg, 0)
    emu.reg_write(UC_X86_REG_SP, 0xFFFE)
    emu.reg_write(UC_X86_REG_IP, LOAD)
    for reg, value in (
        (UC_X86_REG_AX, 0xA55A), (UC_X86_REG_BX, BOARD if preloaded_registers else 0x5AA5),
        (UC_X86_REG_CX, 100 if preloaded_registers else 0xC33C),
        (UC_X86_REG_DX, 0x3CC3),
        (UC_X86_REG_SI, LOAD + direction_offset if preloaded_direction else 0x9696),
        (UC_X86_REG_DI, 0x6969),
        (UC_X86_REG_BP, 0xF00D), (UC_X86_REG_EFLAGS, 0x0002 if df_clear else 0x0400),
    ):
        emu.reg_write(reg, value)
    exits = []

    def on_interrupt(machine, number, _):
        exits.append(number)
        if number == 0x20:
            machine.emu_stop()
        else:
            raise RuntimeError(f"unexpected interrupt {number:#x}")

    emu.hook_add(UC_HOOK_INTR, on_interrupt)
    emu.emu_start(LOAD, MEMORY_SIZE, count=200000)
    if exits != [0x20]:
        regs = {
            "ip": emu.reg_read(UC_X86_REG_IP),
            "di": emu.reg_read(UC_X86_REG_DI),
            "cx": emu.reg_read(UC_X86_REG_CX),
            "si": emu.reg_read(UC_X86_REG_SI),
            "bx": emu.reg_read(UC_X86_REG_BX),
            "bp": emu.reg_read(UC_X86_REG_BP),
        }
        raise AssertionError(f"COM did not return through INT 20h: {exits!r}; registers={regs}")
    if result_in_bx:
        return emu.reg_read(UC_X86_REG_BX) & 0xFF
    if result_in_di or result_in_di_next:
        return emu.reg_read(UC_X86_REG_DI)
    raw = emu.mem_read(RESULT, 2 if word_result else 1)
    return int.from_bytes(raw, "little")


def expected(b, side, single_no_move=False):
    moves = legal(b, side)
    if moves:
        return min(moves)
    if single_no_move:
        return 64
    other = 'O' if side == 'X' else 'X'
    return 64 if legal(b, other) else 65


def main(path, single_no_move=False, signed_encoding=False, mailbox_index=False, mailbox_no_move=0, negative_opponent=False, word_result=False, df_clear=False, preloaded_registers=False, result_in_bx=False, preloaded_direction=False, result_in_di=False, result_in_di_next=False):
    program = Path(path).read_bytes()
    if not program or len(program) >= BOARD - LOAD:
        raise SystemExit(f"invalid COM image length: {len(program)}")
    count = 0
    # Explicitly exercise every ray and every ray length that fits the board.
    directional_cases = 0
    for dr, dc in DIRECTIONS:
        r, c = 3, 3
        length = 1
        while 0 <= r + (length + 1) * dr < 8 and 0 <= c + (length + 1) * dc < 8:
            b = ['.'] * 64
            for step in range(1, length + 1):
                b[(r + step * dr) * 8 + c + step * dc] = 'O'
            b[(r + (length + 1) * dr) * 8 + c + (length + 1) * dc] = 'X'
            want = (0x1000 + (r + 1) * 10 + c + 2) if result_in_di_next else ((0x1000 + (r + 1) * 10 + c + 1) if (word_result or result_in_di) else (((r + 1) * 10 + c + 1) if mailbox_index else (r * 8 + c)))
            got = execute(program, b, 'X', signed_encoding, negative_opponent, word_result, df_clear, preloaded_registers, result_in_bx, preloaded_direction, result_in_di, result_in_di_next)
            if got != want:
                raise AssertionError(
                    f"direction={(dr, dc)} length={length} want={want} got={got}"
                )
            directional_cases += 1
            length += 1

    for seed in range(12):
        rng = random.Random(0x192 + seed)
        b = initial()
        side = 'X'
        passes = 0
        for turn in range(130):
            moves_now = legal(b, side)
            cell_offset = ((moves_now[0] // 8 + 1) * 10 + (moves_now[0] % 8) + 1) if moves_now else None
            if result_in_di_next:
                want = 0x1000 + cell_offset + 1 if cell_offset is not None else 0x1064
            elif word_result or result_in_di:
                want = 0x1000 + cell_offset if cell_offset is not None else 0x1064
            elif mailbox_index:
                want = cell_offset if cell_offset is not None else mailbox_no_move
            else:
                want = expected(b, side, single_no_move)
            got = execute(program, b, side, signed_encoding, negative_opponent, word_result, df_clear, preloaded_registers, result_in_bx, preloaded_direction, result_in_di, result_in_di_next)
            if got != want:
                raise AssertionError(
                    f"seed={seed} turn={turn} want={want} got={got} board={''.join(b)}"
                )
            count += 1
            if mailbox_index and not moves_now:
                other = 'O' if side == 'X' else 'X'
                if not legal(b, other):
                    break
                side = other
                passes += 1
                if passes > 2:
                    raise AssertionError("pass loop")
                continue
            if want == 65:
                break
            if want == 64 and not mailbox_index:
                other = 'O' if side == 'X' else 'X'
                if single_no_move and not legal(b, other):
                    break
                side = other
                passes += 1
                if passes > 2:
                    raise AssertionError("pass loop")
            else:
                passes = 0
                moves = legal(b, side)
                b = play(b, side, rng.choice(moves))
                side = 'O' if side == 'X' else 'X'
        else:
            raise AssertionError("game did not terminate")
    print(
        f"DOS 8086 Othello COM: PASS ({len(program)} bytes, "
        f"{count} game positions, {directional_cases} directional-ray cases)"
    )


if __name__ == "__main__":
    modes = {
        "full": (False, False, False, 0, False, False),
        "single": (True, False, False, 0, False, False),
        "single-signed": (True, True, False, 0, False, False),
        "single-mailbox": (True, False, True, 0, False, False),
        "single-mailbox-100": (True, False, True, 100, False, False),
        "single-mailbox-100-neg": (True, False, True, 100, True, False),
        "word-mailbox": (True, False, True, 0, True, True),
        "single-mailbox-100-neg-df0": (True, False, True, 100, True, False, True),
        "payload-memory": (True, False, True, 100, True, False, True, True, False),
        "payload-register": (True, False, True, 100, True, False, True, True, True),
        "payload-register-direction": (True, False, True, 100, True, False, True, True, True, True),
        "scan-di": (True, False, True, 100, True, False, True, False, False, False, True),
        "scan-di-next": (True, False, True, 100, True, False, True, False, False, False, False, True),
    }
    if len(sys.argv) not in (2, 3) or (len(sys.argv) == 3 and sys.argv[2] not in modes):
        raise SystemExit("usage: dos8086_test.py PROGRAM.COM [full|single|single-signed]")
    mode = "full" if len(sys.argv) == 2 else sys.argv[2]
    main(sys.argv[1], *modes[mode])
