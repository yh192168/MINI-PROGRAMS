#!/usr/bin/env python3
"""Run the 386 DOS COM calculator in Unicorn with a minimal DOS INT 21h shim."""
from __future__ import annotations

import random
import sys
from collections import deque

from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_INTR
from unicorn.x86_const import (
    UC_X86_REG_CS, UC_X86_REG_DS, UC_X86_REG_ES, UC_X86_REG_SS,
    UC_X86_REG_SP, UC_X86_REG_IP, UC_X86_REG_EAX, UC_X86_REG_EDX, UC_X86_REG_EBX,
    UC_X86_REG_EFLAGS,
)

SEGMENT = 0x1000
LOAD = SEGMENT * 16 + 0x100
MEMORY = 0x200000
MIN = -(1 << 31)
MAX = (1 << 31) - 1


def run(program: bytes, expression: str) -> tuple[str, int]:
    emu = Uc(UC_ARCH_X86, UC_MODE_16)
    emu.mem_map(0, MEMORY)
    emu.mem_write(LOAD, program)
    emu.mem_write(0x20, b"\xF4")  # HLT safety stop if DOS exit is missed
    emu.reg_write(UC_X86_REG_CS, SEGMENT)
    emu.reg_write(UC_X86_REG_DS, SEGMENT)
    emu.reg_write(UC_X86_REG_ES, SEGMENT)
    emu.reg_write(UC_X86_REG_SS, SEGMENT)
    emu.reg_write(UC_X86_REG_IP, 0x100)
    emu.reg_write(UC_X86_REG_SP, 0xFFFE)
    emu.reg_write(UC_X86_REG_EFLAGS, 2)
    output = bytearray()
    state = {"exit": None}
    line = expression.encode("ascii", errors="strict").rstrip(b"\r\n")

    def interrupt(uc: Uc, number: int, _data) -> None:
        if number == 3:
            state["arithmetic"] = (
                uc.reg_read(UC_X86_REG_EAX),
                uc.reg_read(UC_X86_REG_EDX),
                uc.reg_read(UC_X86_REG_EBX),
            )
            return
        if number != 0x21:
            raise AssertionError(f"unexpected DOS interrupt {number:#x}")
        eax = uc.reg_read(UC_X86_REG_EAX)
        ah = (eax >> 8) & 0xFF
        if ah == 0x0A:  # Buffered console input
            dx = uc.reg_read(UC_X86_REG_EDX) & 0xFFFF
            ds = uc.reg_read(UC_X86_REG_DS) & 0xFFFF
            address = ds * 16 + dx
            maximum = uc.mem_read(address, 1)[0]
            payload = line[:max(0, maximum - 1)]
            uc.mem_write(address + 1, bytes([len(payload)]))
            uc.mem_write(address + 2, payload + b"\r")
        elif ah == 0x09:  # '$'-terminated output
            dx = uc.reg_read(UC_X86_REG_EDX) & 0xFFFF
            ds = uc.reg_read(UC_X86_REG_DS) & 0xFFFF
            address = ds * 16 + dx
            while True:
                ch = uc.mem_read(address, 1)[0]
                address += 1
                if ch == ord("$"):
                    break
                output.append(ch)
        elif ah == 0x4C:  # Process termination
            state["exit"] = eax & 0xFF
            uc.emu_stop()
        else:
            raise AssertionError(f"unsupported DOS function AH={ah:02x}")

    emu.hook_add(UC_HOOK_INTR, interrupt)
    emu.emu_start(LOAD, MEMORY - 1, count=200000)
    if state["exit"] is None:
        raise AssertionError("DOS COM candidate did not terminate through INT 21h/4Ch")
    text = output.decode("ascii").replace("\r\n", "\n")
    if line == b"-2147483648*-2147483648":
        print(f"DOS arithmetic state before formatting: {state.get('arithmetic')}", file=sys.stderr)
    return text, state["exit"]


def trunc_div(a: int, b: int) -> int:
    q = abs(a) // abs(b)
    return -q if (a < 0) != (b < 0) else q


def main(path: str) -> None:
    program = open(path, "rb").read()
    cases = {
        "12+30\n": ("42\n", 0),
        "-7 - 8\n": ("-15\n", 0),
        "9*9\n": ("81\n", 0),
        "-7/3\n": ("-2\n", 0),
        "2147483647+2147483647\n": ("4294967294\n", 0),
        "-2147483648/-1\n": ("2147483648\n", 0),
        "0/7\n": ("0\n", 0),
        "1/0\n": ("ERR\n", 1),
        "2147483648+0\n": ("ERR\n", 1),
        "1%2\n": ("ERR\n", 1),
        "abc\n": ("ERR\n", 1),
        "1+2x\n": ("ERR\n", 1),
        "1 + -2\n": ("-1\n", 0),
    }
    checked = 0
    for expression, expected in cases.items():
        actual = run(program, expression)
        assert actual == expected, (expression, actual, expected)
        checked += 1

    edges = [MIN, MIN + 1, -100000, -10, -1, 0, 1, 10, 100000, MAX - 1, MAX]
    for a in edges:
        for b in edges:
            for op in "+-*":
                value = a + b if op == "+" else a - b if op == "-" else a * b
                expected = (f"{value}\n", 0)
                actual = run(program, f"{a}{op}{b}\n")
                assert actual == expected, (a, op, b, actual, expected)
                checked += 1
            if b:
                expected = (f"{trunc_div(a, b)}\n", 0)
            else:
                expected = ("ERR\n", 1)
            actual = run(program, f"{a}/{b}\n")
            assert actual == expected, (a, "/", b, actual, expected)
            checked += 1

    rng = random.Random(0x386)
    for _ in range(80):
        a = rng.randint(MIN, MAX)
        b = rng.randint(MIN, MAX)
        op = rng.choice("+-*/")
        if op == "/" and b == 0:
            b = 1
        value = (a + b if op == "+" else a - b if op == "-" else
                 a * b if op == "*" else trunc_div(a, b))
        expected = (f"{value}\n", 0)
        actual = run(program, f" {a}\t{op}  {b} \n")
        assert actual == expected, (a, op, b, actual, expected)
        checked += 1

    invalid = [
        "", " ", "+", "-", "1", "1+", "+1+", "1 2", "1**2", "1//2",
        "2147483648+0", "-2147483649+0", "0+2147483648",
        "1+2x", "1%2", "1/0", "1+\t", "１２+３",
    ]
    for expression in invalid:
        actual = run(program, expression)
        assert actual == ("ERR\n", 1), (expression, actual)
        checked += 1

    print(f"386 DOS COM calculator tests passed: {checked} cases")


if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: dos386_test.py CALCULATOR.COM")
    main(sys.argv[1])
