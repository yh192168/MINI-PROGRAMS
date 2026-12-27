#!/usr/bin/env python3
"""DOS COM interaction tests for the reduced-rule tiny Shogi game."""
from pathlib import Path
import re
import sys

from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_INTR
from unicorn.x86_const import (
    UC_X86_REG_CS, UC_X86_REG_DS, UC_X86_REG_ES, UC_X86_REG_SS,
    UC_X86_REG_SP, UC_X86_REG_IP, UC_X86_REG_EFLAGS,
)

LOAD = 0x100
MEMORY_SIZE = 0x10000
BOARD = 0x1000
INPUT = 0x1310
OUTPUT = bytearray()


def run(path: str, keys: bytes):
    image = Path(path).read_bytes()
    if len(image) > BOARD - LOAD:
        raise AssertionError(f"COM image overlaps board RAM: {len(image)} bytes")
    emu = Uc(UC_ARCH_X86, UC_MODE_16)
    emu.mem_map(0, MEMORY_SIZE)
    emu.mem_write(0, bytes([0xA5]) * MEMORY_SIZE)
    emu.mem_write(LOAD, image)
    emu.mem_write(0, b"\xcd\x20")
    for reg in (UC_X86_REG_CS, UC_X86_REG_DS, UC_X86_REG_ES, UC_X86_REG_SS):
        emu.reg_write(reg, 0)
    emu.reg_write(UC_X86_REG_SP, 0xFFFE)
    emu.reg_write(UC_X86_REG_EFLAGS, 0x400)
    emu.reg_write(UC_X86_REG_IP, LOAD)
    key_lines = iter(keys.splitlines(keepends=True))
    output = bytearray()
    exits = []

    def on_interrupt(machine, number, _data):
        if number == 0x20:
            exits.append("int20")
            machine.emu_stop()
            return
        if number == 0x29:
            output.append(machine.reg_read(UC_X86_REG_AX) & 0xFF)
            return
        if number != 0x21:
            raise AssertionError(f"unexpected interrupt {number:#x}")
        ax = machine.reg_read(UC_X86_REG_EFLAGS)  # not the function number
        del ax
        from unicorn.x86_const import UC_X86_REG_AX, UC_X86_REG_DX
        ah = (machine.reg_read(UC_X86_REG_AX) >> 8) & 0xFF
        dx = machine.reg_read(UC_X86_REG_DX)
        if ah == 0x09:
            pos = dx
            while True:
                ch = bytes(machine.mem_read(pos, 1))[0]
                if ch == ord("$"):
                    break
                output.append(ch)
                pos += 1
        elif ah == 0x0A:
            try:
                line = next(key_lines)
            except StopIteration:
                line = b"q\r"
            line = line.rstrip(b"\n")
            if not line.endswith(b"\r"):
                line += b"\r"
            maximum = bytes(machine.mem_read(dx, 1))[0]
            data = line[:-1][: max(0, maximum - 1)]
            machine.mem_write(dx + 1, bytes([len(data)]))
            machine.mem_write(dx + 2, data + b"\r")
        else:
            raise AssertionError(f"unsupported DOS function AH={ah:02x}")

    emu.hook_add(UC_HOOK_INTR, on_interrupt)
    emu.emu_start(LOAD, MEMORY_SIZE, timeout=2_000_000, count=2_000_000)
    if exits != ["int20"]:
        raise AssertionError(f"program did not exit through DOS: {exits}")
    # A successful computer reply is four USI coordinate characters and CRLF.
    replies = re.findall(rb"[1-9][a-i][1-9][a-i]\r\n", bytes(output))
    return bytes(output), replies, bytes(emu.mem_read(BOARD, 130))


def main(path: str):
    out, replies, board = run(path, b"7g7f\r2g2f\rq\r")
    if len(replies) != 2:
        raise AssertionError(f"expected two computer replies, got {replies!r}; output={out!r}")
    if board[82] != 0 or board[72] != 1 or board[87] != 0 or board[77] != 1:
        # The test does not assume the computer's chosen reply, but both human
        # pawn moves must have changed the human's original squares.
        raise AssertionError("human pawn moves were not applied to the internal board")

    out, replies, _ = run(path, b"7g7e\r7g7f\rq\r")
    if len(replies) != 1:
        raise AssertionError(f"illegal human move was not rejected: {replies!r}; output={out!r}")

    print(f"Reduced-rule DOS Shogi interaction tests passed; COM size={Path(path).stat().st_size} bytes")
    print("Scope limitation: no promotion, drops, hand pieces, king-safety, or checkmate rules.")


if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: shogi_minimal_game_test.py GAME.COM")
    main(sys.argv[1])
