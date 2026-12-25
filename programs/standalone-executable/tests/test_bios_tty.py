#!/usr/bin/env python3
"""Structural and 16-bit INT 10h contract tests for the BIOS teletype boot sector."""
from __future__ import annotations

from pathlib import Path
import sys

from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_INTR
from unicorn.x86_const import (
    UC_X86_REG_AX,
    UC_X86_REG_BX,
    UC_X86_REG_CS,
    UC_X86_REG_DS,
    UC_X86_REG_ES,
    UC_X86_REG_SS,
    UC_X86_REG_SP,
    UC_X86_REG_IP,
    UC_X86_REG_EFLAGS,
)

LOAD = 0x7C00
VGA_TEXT = 0xB8000
CODE = bytes((0x31,0xDB,0xB8,0x21,0x0E,0xCD,0x10,0xEB,0xFE))


def verify_image(image: bytes) -> None:
    assert len(image) == 512, f"image length={len(image)}, expected 512"
    assert image[:len(CODE)] == CODE, f"unexpected code: {image[:len(CODE)].hex(' ')}"
    assert image[len(CODE):510] == bytes(510-len(CODE)), "non-zero padding"
    assert image[510:512] == b"\x55\xaa", "missing 55 AA boot signature"


def verify_bios_call(image: bytes) -> None:
    emu = Uc(UC_ARCH_X86, UC_MODE_16)
    emu.mem_map(0, 0x100000)
    emu.mem_write(LOAD, image)
    emu.mem_write(VGA_TEXT, b"\x00\x00")
    for reg, value in (
        (UC_X86_REG_CS, 0), (UC_X86_REG_DS, 0x1234),
        (UC_X86_REG_ES, 0x4321), (UC_X86_REG_SS, 0x2000),
        (UC_X86_REG_SP, 0x8000), (UC_X86_REG_AX, 0xA55A),
        (UC_X86_REG_BX, 0xBEEF), (UC_X86_REG_IP, LOAD),
        (UC_X86_REG_EFLAGS, 0x402),
    ):
        emu.reg_write(reg, value)

    calls = []

    def interrupt(machine, number, _user_data):
        if number != 0x10:
            raise AssertionError(f"unexpected interrupt {number:#x}")
        ax = machine.reg_read(UC_X86_REG_AX) & 0xFFFF
        bx = machine.reg_read(UC_X86_REG_BX) & 0xFFFF
        calls.append((number, ax, bx))
        assert ax == 0x0E21, f"INT 10h AX={ax:04x}, expected 0e21"
        assert (bx >> 8) == 0, f"BIOS page BH={bx >> 8}, expected page 0"
        # Model the documented teletype effect at the active page's cursor.
        machine.mem_write(VGA_TEXT, b"\x21\x07")
        machine.emu_stop()

    emu.hook_add(UC_HOOK_INTR, interrupt)
    emu.emu_start(LOAD, 0xFFFF, count=32)
    assert calls == [(0x10,0x0E21,0x0000)], f"INT 10h calls={calls!r}"
    assert bytes(emu.mem_read(VGA_TEXT, 2)) == b"\x21\x07"


def main(path: str) -> None:
    image = Path(path).read_bytes()
    verify_image(image)
    verify_bios_call(image)
    print(f"BIOS teletype boot sector: PASS; image=512 bytes; code={len(CODE)} bytes; INT 10h AH=0Eh")


if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: test_bios_tty.py BOOT-SECTOR.BIN")
    main(sys.argv[1])
