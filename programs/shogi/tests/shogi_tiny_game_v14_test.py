#!/usr/bin/env python3
"""Test v14 stride-15 mailbox: empty, wrong-side, and friendly-target rejection."""
from pathlib import Path
import sys

from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_INTR
from unicorn.x86_const import (
    UC_X86_REG_CS, UC_X86_REG_DS, UC_X86_REG_ES, UC_X86_REG_SS,
    UC_X86_REG_SP, UC_X86_REG_IP, UC_X86_REG_EFLAGS,
    UC_X86_REG_AX, UC_X86_REG_DX,
)

LOAD = 0x100
MEMORY_SIZE = 0x10000
BOARD = 0x1000
BOARD_BYTES = 165


def run(path: str, keys: bytes):
    image = Path(path).read_bytes()
    if len(image) >= BOARD - LOAD:
        raise AssertionError("COM image overlaps the board workspace")
    emu = Uc(UC_ARCH_X86, UC_MODE_16)
    emu.mem_map(0, MEMORY_SIZE)
    emu.mem_write(0, bytes([0xA5]) * MEMORY_SIZE)
    emu.mem_write(LOAD, image)
    emu.mem_write(0, b"\xcd\x20")
    emu.mem_write(0xFFFE, b"\x00\x00")
    for reg in (UC_X86_REG_CS, UC_X86_REG_DS, UC_X86_REG_ES, UC_X86_REG_SS):
        emu.reg_write(reg, 0)
    emu.reg_write(UC_X86_REG_SP, 0xFFFE)
    emu.reg_write(UC_X86_REG_EFLAGS, 0x400)
    emu.reg_write(UC_X86_REG_IP, LOAD)
    inputs = iter(keys.splitlines(keepends=True))
    output = bytearray()
    exits = []

    def interrupt(machine, number, _data):
        if number == 0x20:
            exits.append("dos-exit")
            machine.emu_stop()
            return
        if number != 0x21:
            raise AssertionError(f"unexpected interrupt {number:#x}")
        ax = machine.reg_read(UC_X86_REG_AX)
        ah = (ax >> 8) & 0xFF
        dx = machine.reg_read(UC_X86_REG_DX)
        if ah == 9:
            pos = dx
            while True:
                ch = bytes(machine.mem_read(pos, 1))[0]
                if ch == ord("$"):
                    break
                output.append(ch)
                pos += 1
        elif ah == 0x0A:
            try:
                line = next(inputs)
            except StopIteration:
                line = b"\x03\r"
            line = line.rstrip(b"\n")
            if line.startswith(b"\x03"):
                exits.append("ctrl-c")
                machine.emu_stop()
                return
            if not line.endswith(b"\r"):
                line += b"\r"
            maximum = bytes(machine.mem_read(dx, 1))[0]
            data = line[:-1][:max(0, maximum - 1)]
            machine.mem_write(dx + 1, bytes([len(data)]))
            machine.mem_write(dx + 2, data + b"\r")
        else:
            raise AssertionError(f"unsupported DOS function {ah:#x}")

    emu.hook_add(UC_HOOK_INTR, interrupt)
    emu.emu_start(LOAD, MEMORY_SIZE, timeout=2_000_000, count=2_000_000)
    if exits != ["ctrl-c"]:
        raise AssertionError(f"program did not terminate through Ctrl-C: {exits}")
    board = bytes(emu.mem_read(BOARD, BOARD_BYTES))
    return bytes(output), board


def main(path: str):
    output, board = run(path, b"6061\r0806\r0504\r2625\r7675\r\x03\r")
    expected = b"0001\r\n2031\r\n"
    if output != expected:
        raise AssertionError(f"unexpected computer replies: {output!r}")
    if (board[30] != 0 or board[45] != 0x82 or
        board[32] != 0 or board[48] != 0x84):
        raise AssertionError("computer moves were not applied to the internal board")
    if board[122] != 0 or board[107] != 1 or board[127] != 0 or board[112] != 1:
        raise AssertionError("human moves were not applied to the internal board")
    if board[150] != 2 or board[120] != 1:
        raise AssertionError("same-side destination move changed an occupied square")
    if board[36] != 0x84 or board[51] != 0:
        raise AssertionError("human was able to move an opposing-side piece")
    if board[105] != 0 or board[90] != 0:
        raise AssertionError("empty-source move changed the board")
    print(f"Tiny DOS Shogi stride-15 interaction passed: {Path(path).stat().st_size} bytes")
    print("Reduced rules: trusted move geometry, no promotion, drops, hands, king safety, or checkmate.")

if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: shogi_tiny_game_test.py GAME.COM")
    main(sys.argv[1])
