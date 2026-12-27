#!/usr/bin/env python3
"""Black-box Unicorn tests for the reduced-rules DOS COM game."""
from __future__ import annotations
import sys
from pathlib import Path
from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_INTR
from unicorn.x86_const import (
    UC_X86_REG_AX, UC_X86_REG_CS, UC_X86_REG_DS, UC_X86_REG_ES,
    UC_X86_REG_EIP, UC_X86_REG_EFLAGS, UC_X86_REG_SP, UC_X86_REG_SS,
    UC_X86_REG_DX,
)

LOAD = 0x100
BOARD = 0x1000
MEMORY = 0x10000
DOS_INT = 0x21


def execute(code: bytes, input_bytes: bytes):
    if len(code) >= BOARD - LOAD:
        raise AssertionError("COM program overlaps its board workspace")
    uc = Uc(UC_ARCH_X86, UC_MODE_16)
    uc.mem_map(0, MEMORY)
    uc.mem_write(LOAD, code)
    uc.reg_write(UC_X86_REG_CS, 0)
    uc.reg_write(UC_X86_REG_DS, 0)
    uc.reg_write(UC_X86_REG_ES, 0)
    uc.reg_write(UC_X86_REG_SS, 0)
    uc.reg_write(UC_X86_REG_SP, 0xFFFE)
    uc.reg_write(UC_X86_REG_EFLAGS, 0x202)
    uc.reg_write(UC_X86_REG_EIP, LOAD)

    pending = bytearray(input_bytes)
    output = bytearray()
    exit_code = None

    def interrupt(machine, number, _data):
        nonlocal exit_code
        if number != DOS_INT:
            raise AssertionError(f"unexpected interrupt {number:#x}")
        ax = machine.reg_read(UC_X86_REG_AX)
        ah = (ax >> 8) & 0xFF
        if ah == 0x09:  # print $-terminated string
            dx = machine.reg_read(UC_X86_REG_DX)
            ptr = dx
            while True:
                byte = machine.mem_read(ptr, 1)[0]
                if byte == ord('$'):
                    break
                output.append(byte)
                ptr = (ptr + 1) & 0xFFFF
                if ptr == dx:
                    raise AssertionError("unterminated DOS string")
        elif ah == 0x02:  # write DL
            output.append(machine.reg_read(UC_X86_REG_DX) & 0xFF)
        elif ah == 0x0A:  # buffered keyboard input
            dx = machine.reg_read(UC_X86_REG_DX)
            maximum = machine.mem_read(dx, 1)[0]
            if ord('\r') not in pending:
                raise AssertionError("test input exhausted")
            end = pending.index(ord('\r'))
            line = bytes(pending[:end])
            del pending[:end + 1]
            if len(line) > maximum - 1:
                raise AssertionError("test line exceeds DOS input buffer")
            machine.mem_write(dx + 1, bytes([len(line)]))
            machine.mem_write(dx + 2, line + b"\r")
        elif ah == 0x4C:  # terminate process
            exit_code = ax & 0xFF
            machine.emu_stop()
        else:
            raise AssertionError(f"unsupported DOS function AH={ah:02x}")

    uc.hook_add(UC_HOOK_INTR, interrupt)
    uc.emu_start(LOAD, MEMORY - 1, count=2_000_000)
    if exit_code is None:
        raise AssertionError("DOS COM game did not terminate")
    board = bytes(uc.mem_read(BOARD, 256))
    return output.decode("ascii", errors="replace"), board, exit_code


def main() -> None:
    if len(sys.argv) != 2:
        raise SystemExit("usage: reduced_game_test.py EXECUTABLE")
    code = Path(sys.argv[1]).read_bytes()

    out, board, rc = execute(code, b"e2e3\rq\r")
    assert rc == 0, rc
    assert "REDUCED CHESS v1" in out
    assert "computer: a7a6" in out, out
    assert board[0x24] == 0xFF, f"white pawn e3={board[0x24]:02x}"
    assert board[0x14] == 0, f"e2 not empty: {board[0x14]:02x}"
    assert board[0x50] == 1, f"black pawn a6={board[0x50]:02x}"
    assert board[0x60] == 0, f"a7 not empty: {board[0x60]:02x}"

    out, board, rc = execute(code, b"e2e5\rq\r")
    assert rc == 0, rc
    assert "Illegal move." in out
    assert "computer:" not in out

    out, _board, rc = execute(code, b"q\r")
    assert rc == 0, rc
    assert "computer:" not in out

    print(f"Reduced DOS COM Chess tests: PASS ({len(code)} bytes)")


if __name__ == "__main__":
    main()
