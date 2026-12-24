#!/usr/bin/env python3
"""Execute the 8086 COM start-position probe and verify its in-RAM board."""
from pathlib import Path
import sys

from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_INTR
from unicorn.x86_const import (
    UC_X86_REG_CS, UC_X86_REG_DS, UC_X86_REG_ES,
    UC_X86_REG_SS, UC_X86_REG_SP, UC_X86_REG_IP,
)

BOARD = 0x0200
WIDTH = 11
ROWS = 13
BOARD_BYTES = WIDTH * ROWS
STATE_BYTES = 15
LOAD = 0x0100
MEMORY_SIZE = 0x10000

BACK = [2, 3, 4, 5, 8, 5, 4, 3, 2]


def expected_board() -> bytes:
    cells = bytearray([0xFF] * BOARD_BYTES)
    for row in range(2, 11):
        for col in range(1, 10):
            cells[row * WIDTH + col] = 0

    cells[2 * WIDTH + 1:2 * WIDTH + 10] = bytes(piece | 16 for piece in BACK)
    cells[3 * WIDTH + 2] = 23  # White rook
    cells[3 * WIDTH + 8] = 22  # White bishop
    cells[4 * WIDTH + 1:4 * WIDTH + 10] = bytes([17] * 9)
    cells[8 * WIDTH + 1:8 * WIDTH + 10] = bytes([1] * 9)
    cells[9 * WIDTH + 2] = 6   # Black bishop
    cells[9 * WIDTH + 8] = 7   # Black rook
    cells[10 * WIDTH + 1:10 * WIDTH + 10] = bytes(BACK)
    return bytes(cells)


def main(path: str) -> None:
    program = Path(path).read_bytes()
    if len(program) >= BOARD - LOAD:
        raise SystemExit("COM program overlaps the reserved 143-byte board workspace")

    emu = Uc(UC_ARCH_X86, UC_MODE_16)
    emu.mem_map(0, MEMORY_SIZE)
    emu.mem_write(LOAD, program)

    # DOS COM process setup: DS=ES=SS=CS and RET reaches PSP:0000 (INT 20h).
    emu.mem_write(0, b"\xCD\x20")
    emu.mem_write(0xFFFE, b"\x00\x00")
    for reg in (UC_X86_REG_CS, UC_X86_REG_DS, UC_X86_REG_ES, UC_X86_REG_SS):
        emu.reg_write(reg, 0)
    emu.reg_write(UC_X86_REG_SP, 0xFFFE)
    emu.reg_write(UC_X86_REG_IP, LOAD)

    exits = []

    def on_interrupt(machine, interrupt_number, _user_data):
        exits.append(interrupt_number)
        if interrupt_number == 0x20:
            machine.emu_stop()
        else:
            raise RuntimeError(f"unexpected DOS interrupt {interrupt_number:#x}")

    emu.hook_add(UC_HOOK_INTR, on_interrupt)
    emu.emu_start(LOAD, MEMORY_SIZE, timeout=1_000_000, count=100_000)

    if exits != [0x20]:
        raise SystemExit(f"COM probe did not return to DOS cleanly: {exits!r}")

    actual_board = bytes(emu.mem_read(BOARD, BOARD_BYTES))
    if actual_board != expected_board():
        for i, (actual, expected) in enumerate(zip(actual_board, expected_board())):
            if actual != expected:
                raise SystemExit(
                    f"board mismatch at row={i // WIDTH}, col={i % WIDTH}: "
                    f"got {actual:#04x}, expected {expected:#04x}"
                )

    state = bytes(emu.mem_read(BOARD + BOARD_BYTES, STATE_BYTES))
    if state != bytes(STATE_BYTES):
        raise SystemExit(f"hand/side state not zero-initialized: {state.hex()}")

    print(
        f"8086 COM start-position probe passed: {len(program)} file bytes, "
        f"{BOARD_BYTES} board RAM bytes + {STATE_BYTES} state RAM bytes"
    )


if __name__ == "__main__":
    main(sys.argv[1] if len(sys.argv) > 1 else "build/probes/shogi-startpos.com")
