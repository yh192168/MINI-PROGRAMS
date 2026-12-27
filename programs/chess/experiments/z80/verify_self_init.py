#!/usr/bin/env python3
"""Independent small Z80 interpreter for the 100-byte board-editor image.

Only opcodes used by text-loop-100.asm are implemented. Spectrum RST 16 is
modelled as PRINT-A followed by RET, and LAST_K is supplied by a delayed
keyboard test double. This is not a full Z80 or Spectrum emulator.
"""
from hashlib import sha256
from pathlib import Path
import sys

LOAD = 0x7530
LAST_K = 0x5C08
BOARD = 0x9000
IMAGE_SIZE = 100
DISPLAY_SIZE = 72
OUTPUT_SIZE = DISPLAY_SIZE * 2


class Z80Subset:
    def __init__(self, image, keys):
        if len(image) != IMAGE_SIZE:
            raise ValueError(f"expected {IMAGE_SIZE} bytes, got {len(image)}")
        self.mem = bytearray(65536)
        self.mem[LOAD:LOAD + len(image)] = image
        self.pc = LOAD
        self.sp = 0xFFFE
        self.a = self.b = self.c = 0
        self.d = self.e = self.h = self.l = 0
        self.zero = False
        self.keys = keys
        self.key_index = 0
        self.pending_key = 0
        self.key_delay = 0
        self.output = bytearray()
        self.steps = 0

    @property
    def hl(self):
        return (self.h << 8) | self.l

    @hl.setter
    def hl(self, value):
        self.h = (value >> 8) & 255
        self.l = value & 255

    @property
    def de(self):
        return (self.d << 8) | self.e

    @de.setter
    def de(self, value):
        self.d = (value >> 8) & 255
        self.e = value & 255

    @property
    def bc(self):
        return (self.b << 8) | self.c

    @bc.setter
    def bc(self, value):
        self.b = (value >> 8) & 255
        self.c = value & 255

    def read(self, address):
        address &= 0xFFFF
        if address == LAST_K and self.key_delay:
            self.key_delay -= 1
            if self.key_delay == 0:
                self.mem[LAST_K] = self.pending_key
        return self.mem[address]

    def write(self, address, value):
        address &= 0xFFFF
        value &= 255
        self.mem[address] = value
        if address == LAST_K and value == 0 and self.key_index < len(self.keys):
            self.pending_key = self.keys[self.key_index]
            self.key_index += 1
            self.key_delay = 3

    def fetch(self):
        value = self.mem[self.pc]
        self.pc = (self.pc + 1) & 0xFFFF
        return value

    def fetch_word(self):
        low = self.fetch()
        return low | (self.fetch() << 8)

    def push(self, value):
        self.sp = (self.sp - 1) & 0xFFFF
        self.mem[self.sp] = (value >> 8) & 255
        self.sp = (self.sp - 1) & 0xFFFF
        self.mem[self.sp] = value & 255

    def pop(self):
        low = self.mem[self.sp]
        self.sp = (self.sp + 1) & 0xFFFF
        high = self.mem[self.sp]
        self.sp = (self.sp + 1) & 0xFFFF
        return low | (high << 8)

    def step(self):
        opcode_address = self.pc
        opcode = self.fetch()

        if opcode == 0x21:                   # LD HL,nn
            self.hl = self.fetch_word()
        elif opcode == 0x06:                 # LD B,n
            self.b = self.fetch()
        elif opcode == 0x36:                 # LD (HL),n
            self.write(self.hl, self.fetch())
        elif opcode == 0x23:                 # INC HL
            self.hl = (self.hl + 1) & 0xFFFF
        elif opcode == 0x10:                 # DJNZ e
            offset = self.fetch()
            if offset >= 128:
                offset -= 256
            self.b = (self.b - 1) & 255
            if self.b:
                self.pc = (self.pc + offset) & 0xFFFF
        elif opcode == 0xE5:                 # PUSH HL
            self.push(self.hl)
        elif opcode == 0x11:                 # LD DE,nn
            self.de = self.fetch_word()
        elif opcode == 0x01:                 # LD BC,nn
            self.bc = self.fetch_word()
        elif opcode == 0xED:                 # LDIR
            if self.fetch() != 0xB0:
                raise AssertionError("unexpected ED opcode")
            while self.bc:
                self.write(self.de, self.read(self.hl))
                self.hl = (self.hl + 1) & 0xFFFF
                self.de = (self.de + 1) & 0xFFFF
                self.bc = (self.bc - 1) & 0xFFFF
        elif opcode == 0xE1:                 # POP HL
            self.hl = self.pop()
        elif opcode == 0x7E:                 # LD A,(HL)
            self.a = self.read(self.hl)
        elif opcode == 0xEE:                 # XOR n
            self.a ^= self.fetch()
        elif opcode == 0x12:                 # LD (DE),A
            self.write(self.de, self.a)
        elif opcode == 0x13:                 # INC DE
            self.de = (self.de + 1) & 0xFFFF
        elif opcode == 0x1A:                 # LD A,(DE)
            self.a = self.read(self.de)
        elif opcode == 0xD7:                 # RST 16: Spectrum PRINT-A then RET
            self.output.append(self.a)
        elif opcode == 0x7B:                 # LD A,E
            self.a = self.e
        elif opcode == 0xE6:                 # AND n
            self.a &= self.fetch()
            self.zero = self.a == 0
        elif opcode == 0x20:                 # JR NZ,e
            offset = self.fetch()
            if offset >= 128:
                offset -= 256
            if not self.zero:
                self.pc = (self.pc + offset) & 0xFFFF
        elif opcode == 0x3E:                 # LD A,n
            self.a = self.fetch()
        elif opcode == 0xCD:                 # CALL nn
            target = self.fetch_word()
            self.push(self.pc)
            self.pc = target
        elif opcode == 0x81:                 # ADD A,C
            self.a = (self.a + self.c) & 255
            self.zero = self.a == 0
        elif opcode == 0x57:                 # LD D,A
            self.d = self.a
        elif opcode == 0x5F:                 # LD E,A
            self.e = self.a
        elif opcode == 0x26:                 # LD H,n
            self.h = self.fetch()
        elif opcode == 0x6A:                 # LD L,D
            self.l = self.d
        elif opcode == 0x6B:                 # LD L,E
            self.l = self.e
        elif opcode == 0x77:                 # LD (HL),A
            self.write(self.hl, self.a)
        elif opcode == 0x18:                 # JR e
            offset = self.fetch()
            if offset >= 128:
                offset -= 256
            self.pc = (self.pc + offset) & 0xFFFF
        elif opcode == 0xAF:                 # XOR A
            self.a = 0
            self.zero = True
        elif opcode == 0xB6:                 # OR (HL)
            self.a |= self.read(self.hl)
            self.zero = self.a == 0
        elif opcode == 0x28:                 # JR Z,e
            offset = self.fetch()
            if offset >= 128:
                offset -= 256
            if self.zero:
                self.pc = (self.pc + offset) & 0xFFFF
        elif opcode == 0xC9:                 # RET
            self.pc = self.pop()
        else:
            raise AssertionError(
                f"unsupported opcode {opcode:02X} at {opcode_address:04X}"
            )

    def run_until_two_boards(self):
        while len(self.output) < OUTPUT_SIZE and self.steps < 12000:
            self.steps += 1
            self.step()
        if len(self.output) != OUTPUT_SIZE or self.key_index != 2:
            raise AssertionError(
                f"unfinished: output={len(self.output)}, keys={self.key_index}, "
                f"pc=0x{self.pc:04x}"
            )


def initial_position():
    board = bytearray(b"." * 64)
    white = b"RNBQKBNRPPPPPPPP"
    board[:16] = white
    for index, piece in enumerate(white):
        board[48 + index] = piece ^ 0x20
    return board


def render(board):
    result = bytearray()
    for index, piece in enumerate(board):
        result.append(piece)
        if (index & 7) == 7:
            result.append(13)
    return result


def verify(binary_path):
    image = Path(binary_path).read_bytes()
    if len(image) != IMAGE_SIZE:
        raise AssertionError(f"image has {len(image)} bytes, not 100")
    print(f"binary=100 B sha256={sha256(image).hexdigest()}")

    original = initial_position()
    expected_first = render(original)
    total_steps = 0

    for source in range(64):
        for target in range(64):
            keys = bytes((33 + source, 33 + target))
            cpu = Z80Subset(image, keys)

            # Poison the board: the image must generate its own initial state.
            cpu.mem[BOARD:BOARD + 64] = b"\xCC" * 64

            expected_after = bytearray(original)
            expected_after[source] = ord(".")
            expected_after[target] = original[source]
            expected_second = render(expected_after)

            cpu.run_until_two_boards()

            if cpu.output[:DISPLAY_SIZE] != expected_first:
                raise AssertionError(f"initial screen differs for {source}->{target}")
            if cpu.output[DISPLAY_SIZE:] != expected_second:
                raise AssertionError(f"updated screen differs for {source}->{target}")
            if cpu.mem[BOARD:BOARD + 64] != expected_after:
                raise AssertionError(f"RAM board differs for {source}->{target}")

            total_steps += cpu.steps

    print(
        f"PASS: 4096/4096 moves; {OUTPUT_SIZE * 4096:,} display bytes; "
        f"{total_steps:,} interpreted instructions"
    )


if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: verify_self_init.py text-loop-100.bin")
    verify(sys.argv[1])
