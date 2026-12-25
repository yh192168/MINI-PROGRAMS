#!/usr/bin/env python3
"""Structural and 16-bit execution tests for the bare-metal boot sector."""
from __future__ import annotations

from pathlib import Path
import sys

from unicorn import Uc, UC_ARCH_X86, UC_MODE_16
from unicorn.x86_const import (
    UC_X86_REG_AX,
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
SECTOR_SIZE = 512
CODE = bytes((
    0xB8, 0x00, 0xB8,       # mov ax, 0xb800
    0x8E, 0xC0,             # mov es, ax
    0xB8, 0x21, 0x0E,       # mov ax, 0x0e21 ('!' / bright yellow)
    0x26, 0xA3, 0x00, 0x00, # mov [es:0], ax
    0xEB, 0xFE,             # jmp short $
))


def verify_image(image: bytes) -> None:
    assert len(image) == SECTOR_SIZE, f"boot image is {len(image)} bytes, not 512"
    assert image[:len(CODE)] == CODE, (
        f"unexpected machine code: {image[:len(CODE)].hex(' ')}"
    )
    assert image[len(CODE):510] == bytes(510 - len(CODE)), "non-zero boot padding"
    assert image[510:512] == b"\x55\xaa", "missing BIOS boot signature 55 AA"


def verify_execution(image: bytes) -> None:
    emu = Uc(UC_ARCH_X86, UC_MODE_16)
    emu.mem_map(0, 0x100000)
    emu.mem_write(LOAD, image)
    emu.mem_write(VGA_TEXT, b"\x00\x00")

    # Use hostile register values and DF=1. The program must initialize ES
    # itself and must not depend on string instructions or caller data.
    emu.reg_write(UC_X86_REG_CS, 0)
    emu.reg_write(UC_X86_REG_DS, 0x1234)
    emu.reg_write(UC_X86_REG_ES, 0x4321)
    emu.reg_write(UC_X86_REG_SS, 0x2000)
    emu.reg_write(UC_X86_REG_SP, 0x8000)
    emu.reg_write(UC_X86_REG_AX, 0xA55A)
    emu.reg_write(UC_X86_REG_IP, LOAD)
    emu.reg_write(UC_X86_REG_EFLAGS, 0x402)

    # The final short jump is intentional; stop after several iterations.
    emu.emu_start(LOAD, 0xFFFF, count=32)
    actual = bytes(emu.mem_read(VGA_TEXT, 2))
    expected = b"\x21\x0e"
    assert actual == expected, (
        f"VGA cell is {actual.hex(' ')}, expected {expected.hex(' ')}"
    )


def main(path: str) -> None:
    image = Path(path).read_bytes()
    verify_image(image)
    verify_execution(image)
    print(
        f"bare-metal boot sector: PASS; image={len(image)} bytes; "
        f"code={len(CODE)} bytes; VGA cell=0x0e21"
    )


if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: test_boot.py BOOT-SECTOR.BIN")
    main(sys.argv[1])
