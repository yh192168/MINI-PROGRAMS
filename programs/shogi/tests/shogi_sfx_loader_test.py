#!/usr/bin/env python3
"""Verify that the DOS 8086 self-extractor recreates its exact payload at 2000h."""
from pathlib import Path
import sys

from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_CODE, UC_HOOK_INTR
from unicorn.x86_const import (
    UC_X86_REG_AX, UC_X86_REG_CS, UC_X86_REG_DS, UC_X86_REG_ES,
    UC_X86_REG_SS, UC_X86_REG_SP, UC_X86_REG_IP, UC_X86_REG_EFLAGS,
)

LOAD = 0x100
TARGET = 0x2000
MEMORY_SIZE = 0x10000


def main(sfx_path: str, payload_path: str) -> None:
    image = Path(sfx_path).read_bytes()
    expected = Path(payload_path).read_bytes()
    if len(image) > TARGET - LOAD:
        raise AssertionError("SFX image overlaps its decompression destination")

    emu = Uc(UC_ARCH_X86, UC_MODE_16)
    emu.mem_map(0, MEMORY_SIZE)
    emu.mem_write(0, b"\xa5" * MEMORY_SIZE)
    emu.mem_write(LOAD, image)
    emu.mem_write(0, b"\xcd\x20")
    for reg in (UC_X86_REG_CS, UC_X86_REG_DS, UC_X86_REG_ES, UC_X86_REG_SS):
        emu.reg_write(reg, 0)
    emu.reg_write(UC_X86_REG_SP, 0xFFFE)
    emu.reg_write(UC_X86_REG_EFLAGS, 0x400)
    emu.reg_write(UC_X86_REG_IP, LOAD)
    reached = []

    def on_code(machine, address, _size, _data):
        if address == TARGET:
            actual = bytes(machine.mem_read(TARGET, len(expected)))
            if actual != expected:
                mismatch = next(i for i, (a, b) in enumerate(zip(actual, expected)) if a != b)
                raise AssertionError(
                    f"decompressed payload mismatch at +{mismatch:#x}: "
                    f"got {actual[mismatch:mismatch+8].hex()} "
                    f"expected {expected[mismatch:mismatch+8].hex()}"
                )
            reached.append(address)
            machine.emu_stop()

    def on_interrupt(machine, number, _data):
        raise AssertionError(f"unexpected interrupt {number:#x} before payload entry")

    emu.hook_add(UC_HOOK_CODE, on_code)
    emu.hook_add(UC_HOOK_INTR, on_interrupt)
    try:
        emu.emu_start(LOAD, MEMORY_SIZE, timeout=2_000_000, count=2_000_000)
    except Exception as exc:
        ip = emu.reg_read(UC_X86_REG_IP)
        ax = emu.reg_read(UC_X86_REG_AX)
        raise AssertionError(f"SFX did not reach payload; IP={ip:#06x} AX={ax:#06x}: {exc}") from exc
    if reached != [TARGET]:
        raise AssertionError(f"SFX did not transfer control to {TARGET:#06x}; reached={reached}")
    print(f"Self-extractor rebuilt exact payload: {len(expected)} bytes; SFX image={len(image)} bytes")


if __name__ == "__main__":
    if len(sys.argv) != 3:
        raise SystemExit("usage: shogi_sfx_loader_test.py GAME.SFX PAYLOAD.BIN")
    main(sys.argv[1], sys.argv[2])
