#!/usr/bin/env python3
"""Subset Z80 interpreter for the 40 B / 48 B Spectrum board-editor probes.

This models only opcodes used by those images. RST 16 is modelled as a
Spectrum PRINT-A call that emits A and returns. LAST_K is a delayed-key
mock. This is not a complete Z80 or Spectrum emulator.
"""
import hashlib
import sys
from pathlib import Path

LOAD, LAST_K, BOARD = 0x7530, 0x5C08, 0x9000
RST16, BOARD_BYTES, OUTPUT_BYTES = 0x0010, 72, 144

class CPU:
    def __init__(self, image, safe=False):
        self.m = bytearray(65536)
        self.m[LOAD:LOAD + len(image)] = image
        self.pc, self.sp, self.iy = LOAD, 0xFFFE, 0x5C3A
        self.a = self.b = self.c = self.d = self.e = self.h = self.l = 0
        self.out, self.keys, self.ki = [], b"", 0
        self.pending, self.delay, self.steps = 0, 0, 0
        if safe:
            self.m[0x5C3B] = self.m[0x5C6A] = 8

    @property
    def hl(self): return self.h * 256 + self.l
    @hl.setter
    def hl(self, v): self.h, self.l = (v >> 8) & 255, v & 255
    @property
    def de(self): return self.d * 256 + self.e
    @de.setter
    def de(self, v): self.d, self.e = (v >> 8) & 255, v & 255
    @property
    def bc(self): return self.b * 256 + self.c
    @bc.setter
    def bc(self, v): self.b, self.c = (v >> 8) & 255, v & 255

    def read(self, addr):
        addr &= 65535
        if addr == LAST_K and self.delay:
            self.delay -= 1
            if self.delay == 0:
                self.m[addr] = self.pending
        return self.m[addr]

    def write(self, addr, value):
        addr &= 65535
        value &= 255
        self.m[addr] = value
        if addr == LAST_K and value == 0 and self.ki < len(self.keys):
            self.pending = self.keys[self.ki]
            self.ki += 1
            self.delay = 3

    def fetch(self):
        x = self.m[self.pc]
        self.pc = (self.pc + 1) & 65535
        return x

    def word(self):
        lo = self.fetch()
        return lo | (self.fetch() << 8)

    def push(self, v):
        self.sp = (self.sp - 1) & 65535
        self.m[self.sp] = (v >> 8) & 255
        self.sp = (self.sp - 1) & 65535
        self.m[self.sp] = v & 255

    def pop(self):
        lo = self.m[self.sp]
        self.sp = (self.sp + 1) & 65535
        hi = self.m[self.sp]
        self.sp = (self.sp + 1) & 65535
        return lo | (hi << 8)

    def step(self):
        at = self.pc
        op = self.fetch()
        if op == 0x21: self.hl = self.word()
        elif op == 0x11: self.de = self.word()
        elif op == 0x01: self.bc = self.word()
        elif op == 0x1A: self.a = self.read(self.de)
        elif op == 0xD7: self.out.append(self.a)  # PRINT-A; RET
        elif op == 0x13: self.de = (self.de + 1) & 65535
        elif op == 0x10:
            d = self.fetch(); d = d - 256 if d >= 128 else d
            self.b = (self.b - 1) & 255
            if self.b: self.pc = (self.pc + d) & 65535
        elif op == 0xCD:
            dest = self.word(); self.push(self.pc); self.pc = dest
        elif op == 0x81: self.a = (self.a + self.c) & 255
        elif op == 0x57: self.d = self.a
        elif op == 0x5F: self.e = self.a
        elif op == 0x26: self.h = self.fetch()
        elif op == 0x6A: self.l = self.d
        elif op == 0x6B: self.l = self.e
        elif op == 0x7E: self.a = self.read(self.hl)
        elif op == 0x36: self.write(self.hl, self.fetch())
        elif op == 0x77: self.write(self.hl, self.a)
        elif op == 0x18:
            d = self.fetch(); d = d - 256 if d >= 128 else d
            self.pc = (self.pc + d) & 65535
        elif op == 0xAF: self.a = 0
        elif op == 0xB6: self.a = (self.a | self.read(self.hl)) & 255
        elif op == 0x28:
            d = self.fetch(); d = d - 256 if d >= 128 else d
            if self.a == 0: self.pc = (self.pc + d) & 65535
        elif op == 0xC9: self.pc = self.pop()
        elif op == 0xDD:
            if self.fetch() != 0xCB: raise AssertionError("bad DD prefix")
            d = self.fetch(); d = d - 256 if d >= 128 else d
            if self.fetch() != 0x9E: raise AssertionError("bad DDCB opcode")
            addr = (self.iy + d) & 65535
            self.write(addr, self.read(addr) & 0xF7)
        else:
            raise AssertionError(f"unsupported opcode {op:02x} at {at:04x}")

    def run(self, keys):
        self.keys, self.ki, self.delay, self.out = keys, 0, 0, []
        self.m[LAST_K] = 0
        while len(self.out) < OUTPUT_BYTES and self.steps < 8000:
            self.steps += 1
            self.step()
        return len(self.out) == OUTPUT_BYTES and self.ki == 2

def board_start():
    b = bytearray(b"." * BOARD_BYTES)
    b[0:8], b[9:17] = b"RNBQKBNR", b"PPPPPPPP"
    b[54:62], b[63:71] = b"pppppppp", b"rnbqkbnr"
    for r in range(8): b[8 + 9*r] = 13
    return b

def verify(path, size, safe):
    image = path.read_bytes()
    assert len(image) == size, (path, len(image), size)
    steps = 0
    for src in range(64):
        for dst in range(64):
            s = (src // 8) * 9 + src % 8
            t = (dst // 8) * 9 + dst % 8
            cpu = CPU(image, safe)
            before = board_start()
            cpu.m[BOARD:BOARD+72] = before
            after = bytearray(before)
            after[s], after[t] = ord("."), before[s]
            assert cpu.run(bytes((33+s, 33+t))), (path.name, src, dst, "incomplete")
            assert bytes(cpu.out[:72]) == bytes(before), (path.name, src, dst, "display1")
            assert bytes(cpu.out[72:]) == bytes(after), (path.name, src, dst, "display2")
            assert bytes(cpu.m[BOARD:BOARD+72]) == bytes(after), (path.name, src, dst, "board")
            if safe:
                assert not (cpu.m[0x5C3B] & 8), "K mode not cleared"
                assert not (cpu.m[0x5C6A] & 8), "Caps Lock not cleared"
            steps += cpu.steps
    print(f"PASS {path.name}: {size} B; sha256={hashlib.sha256(image).hexdigest()}; "
          f"4096/4096 transitions; 589824 output bytes; {steps} instructions")

if __name__ == "__main__":
    if len(sys.argv) != 3:
        raise SystemExit("usage: verify_square_symbol.py text-loop-40.bin text-loop-48.bin")
    verify(Path(sys.argv[1]), 40, False)
    verify(Path(sys.argv[2]), 48, True)
