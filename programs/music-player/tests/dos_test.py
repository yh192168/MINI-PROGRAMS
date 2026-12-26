#!/usr/bin/env python3
"""Verify PIT speaker writes and BIOS note durations for the DOS COM score."""
import sys
from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_INTR, UC_HOOK_INSN
from unicorn.x86_const import (
    UC_X86_REG_CS, UC_X86_REG_DS, UC_X86_REG_ES, UC_X86_REG_SS,
    UC_X86_REG_IP, UC_X86_REG_SP, UC_X86_REG_EAX, UC_X86_REG_ECX,
    UC_X86_REG_EDX, UC_X86_INS_IN, UC_X86_INS_OUT,
)

SEG = 0x1000
LOAD = SEG * 16 + 0x100
emu = Uc(UC_ARCH_X86, UC_MODE_16)
emu.mem_map(0, 0x200000)
program = open(sys.argv[1], "rb").read()
emu.mem_write(LOAD, program)
for reg, value in (
    (UC_X86_REG_CS, SEG), (UC_X86_REG_DS, SEG), (UC_X86_REG_ES, SEG),
    (UC_X86_REG_SS, SEG), (UC_X86_REG_IP, 0x100), (UC_X86_REG_SP, 0xFFFE),
):
    emu.reg_write(reg, value)

ports = []
waits = []
state = {"exit": False}

def out_hook(uc, port, size, value, _data):
    ports.append((port, size, value & ((1 << (size * 8)) - 1)))

def in_hook(uc, port, size, _data):
    return 0

def intr(uc, number, _data):
    if number == 0x15:
        eax = uc.reg_read(UC_X86_REG_EAX)
        assert ((eax >> 8) & 0xFF) == 0x86, hex(eax)
        cx = uc.reg_read(UC_X86_REG_ECX) & 0xFFFF
        dx = uc.reg_read(UC_X86_REG_EDX) & 0xFFFF
        waits.append((cx << 16) | dx)
        return
    if number == 0x21:
        eax = uc.reg_read(UC_X86_REG_EAX)
        assert ((eax >> 8) & 0xFF) == 0x4C, hex(eax)
        state["exit"] = (eax & 0xFF) == 0
        uc.emu_stop()
        return
    raise AssertionError(f"unexpected interrupt {number:#x}")

emu.hook_add(UC_HOOK_INSN, out_hook, None, 1, 0, UC_X86_INS_OUT)
emu.hook_add(UC_HOOK_INSN, in_hook, None, 1, 0, UC_X86_INS_IN)
emu.hook_add(UC_HOOK_INTR, intr)
emu.emu_start(LOAD, 0x1FFFFF, count=100000)
assert state["exit"], "DOS program did not exit cleanly"
assert waits == [200000, 200000, 400000], waits
assert sum(1 for p, _, _ in ports if p == 0x42) == 6, ports
assert sum(1 for p, _, _ in ports if p == 0x43) == 3, ports
assert sum(1 for p, _, _ in ports if p == 0x61) == 6, ports
print(f"PC speaker playback interface tests passed: {len(waits)} notes")
