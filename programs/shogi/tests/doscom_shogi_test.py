#!/usr/bin/env python3
"""Execute the DOS COM Shogi frontend in Unicorn with DOS handle I/O hooks."""
from pathlib import Path
import sys

from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_INTR
from unicorn.x86_const import (
    UC_X86_REG_AX, UC_X86_REG_BX, UC_X86_REG_CS, UC_X86_REG_DS,
    UC_X86_REG_EFLAGS, UC_X86_REG_ES, UC_X86_REG_IP, UC_X86_REG_SP,
    UC_X86_REG_SS, UC_X86_REG_CX, UC_X86_REG_DX,
)

LOAD = 0x100
MEMORY_SIZE = 0x10000


def run(path: str, data: bytes):
    image = Path(path).read_bytes()
    if len(image) >= MEMORY_SIZE - LOAD:
        raise AssertionError("COM image is too large for a 64 KiB segment")

    emu = Uc(UC_ARCH_X86, UC_MODE_16)
    emu.mem_map(0, MEMORY_SIZE)
    emu.mem_write(0, bytes(MEMORY_SIZE))
    emu.mem_write(LOAD, image)
    emu.mem_write(0, b"\xcd\x20")
    emu.mem_write(0xFFFE, b"\x00\x00")

    for reg in (UC_X86_REG_CS, UC_X86_REG_DS, UC_X86_REG_ES, UC_X86_REG_SS):
        emu.reg_write(reg, 0)
    emu.reg_write(UC_X86_REG_SP, 0xFFFE)
    emu.reg_write(UC_X86_REG_EFLAGS, 0x202)
    emu.reg_write(UC_X86_REG_IP, LOAD)

    input_data = bytearray(data)
    output = bytearray()
    exits = []

    def interrupt(machine, number, _opaque):
        if number == 0x20:
            exits.append(("int20", 0))
            machine.emu_stop()
            return
        if number != 0x21:
            raise AssertionError(f"unexpected interrupt {number:#x}")

        ax = machine.reg_read(UC_X86_REG_AX)
        ah = (ax >> 8) & 0xFF
        bx = machine.reg_read(UC_X86_REG_BX)
        cx = machine.reg_read(UC_X86_REG_CX)
        dx = machine.reg_read(UC_X86_REG_DX)
        ds = machine.reg_read(UC_X86_REG_DS)

        if ah == 0x3F:  # DOS read(handle, DS:DX, CX)
            if bx != 0:
                raise AssertionError(f"unexpected read handle {bx}")
            count = min(cx, len(input_data))
            if count:
                machine.mem_write((ds << 4) + dx, bytes(input_data[:count]))
                del input_data[:count]
            machine.reg_write(UC_X86_REG_AX, count)
            machine.reg_write(
                UC_X86_REG_EFLAGS,
                machine.reg_read(UC_X86_REG_EFLAGS) & ~1,
            )
        elif ah == 0x40:  # DOS write(handle, DS:DX, CX)
            if bx not in (1, 2):
                raise AssertionError(f"unexpected write handle {bx}")
            output.extend(machine.mem_read((ds << 4) + dx, cx))
            machine.reg_write(UC_X86_REG_AX, cx)
            machine.reg_write(
                UC_X86_REG_EFLAGS,
                machine.reg_read(UC_X86_REG_EFLAGS) & ~1,
            )
        elif ah == 2:  # DOS write character in DL
            output.append(dx & 0xFF)
            machine.reg_write(
                UC_X86_REG_EFLAGS,
                machine.reg_read(UC_X86_REG_EFLAGS) & ~1,
            )
        elif ah == 0x4C:  # DOS terminate process
            exits.append(("int21", ax & 0xFF))
            machine.emu_stop()
        else:
            raise AssertionError(f"unsupported DOS INT 21h function AH={ah:02x}")

    emu.hook_add(UC_HOOK_INTR, interrupt)
    emu.emu_start(LOAD, MEMORY_SIZE, timeout=10_000_000, count=10_000_000)
    if not exits:
        raise AssertionError("program did not terminate through DOS")

    return bytes(output), exits


def main(path: str):
    # DOS console submits CR; redirected text commonly uses CRLF.
    for newline in (b"\r", b"\r\n", b"\n"):
        output, _ = run(path, b"7g7f" + newline + b"2g2f" + newline + b"q" + newline)
        text = output.decode("ascii", errors="replace").replace("\r", "")
        if "SHOGI (B:YOU W:CPU)" not in text:
            raise AssertionError(f"missing game banner: {text!r}")
        if text.count("CPU: ") != 2:
            raise AssertionError(f"expected two computer replies for {newline!r}: {text!r}")
        if "> " not in text or "B:" not in text or "W:" not in text:
            raise AssertionError(f"missing terminal state: {text!r}")

    invalid, _ = run(path, b"7g7e\r\n7g7f\r\nq\r\n")
    invalid_text = invalid.decode("ascii", errors="replace")
    if "ILLEGAL" not in invalid_text or "CPU: " not in invalid_text:
        raise AssertionError(f"illegal human move was not rejected: {invalid_text!r}")

    malformed, _ = run(path, b"qbad\r\nq\r\n")
    if "ILLEGAL" not in malformed.decode("ascii", errors="replace"):
        raise AssertionError("qbad was accepted as a quit command")

    missing_drop, _ = run(path, b"P*5e\r\nq\r\n")
    if "ILLEGAL" not in missing_drop.decode("ascii", errors="replace"):
        raise AssertionError("drop without a pawn in hand was accepted")

    print(f"DOS COM Shogi tests passed: {Path(path).stat().st_size} bytes")
    print("Tested CR, CRLF and LF input, legal moves, CPU replies, invalid geometry, malformed quit, and illegal drop.")

if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: doscom_shogi_test.py GAME.COM")
    main(sys.argv[1])
