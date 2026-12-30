#!/usr/bin/env python3
"""DOS COM interaction tests for the reduced-rule tiny Shogi game."""
from pathlib import Path
import re
import sys

from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_INTR, UC_HOOK_CODE
from unicorn.x86_const import (
    UC_X86_REG_AX, UC_X86_REG_BX, UC_X86_REG_DX, UC_X86_REG_CS, UC_X86_REG_DS,
    UC_X86_REG_ES, UC_X86_REG_SS, UC_X86_REG_SP, UC_X86_REG_IP,
    UC_X86_REG_EFLAGS, UC_X86_REG_CX,
)

LOAD = 0x100
MEMORY_SIZE = 0x10000
BOARD = 0x1000
INPUT = 0x1310
OUTPUT = bytearray()


def run(path: str, keys: bytes, board_setup: bytes | None = None, board_base: int = BOARD, board_span: int = 130, assert_ch_zero_at_generator: bool = False, assert_input_after_image: bool = False, assert_input_in_consumed_code: bool = False, assert_first_generator_cx_zero: bool = False):
    image = Path(path).read_bytes()
    if len(image) > board_base - LOAD:
        raise AssertionError(f"COM image overlaps board RAM: {len(image)} bytes")
    emu = Uc(UC_ARCH_X86, UC_MODE_16)
    emu.mem_map(0, MEMORY_SIZE)
    emu.mem_write(0, bytes([0xA5]) * MEMORY_SIZE)
    emu.mem_write(LOAD, image)
    emu.mem_write(0, b"\xcd\x20")
    # DOS initializes the COM stack with a zero return word; RET reaches PSP:0000.
    emu.mem_write(0xFFFE, b"\x00\x00")
    for reg in (UC_X86_REG_CS, UC_X86_REG_DS, UC_X86_REG_ES, UC_X86_REG_SS):
        emu.reg_write(reg, 0)
    emu.reg_write(UC_X86_REG_SP, 0xFFFE)
    emu.reg_write(UC_X86_REG_EFLAGS, 0x400)
    emu.reg_write(UC_X86_REG_IP, LOAD)
    key_lines = iter(keys.splitlines(keepends=True))
    output = bytearray()
    exits = []
    setup_applied = [False]
    dos_cx_before = [None]
    executed_before_input = set()
    input_started = [False]
    input_overwrite_range = set()
    generator_entries = [0]

    def on_code(machine, address, size, _data):
        if assert_input_in_consumed_code:
            current_bytes = set(range(address, address + size))
            if not input_started[0]:
                executed_before_input.update(current_bytes)
            elif current_bytes & input_overwrite_range:
                raise AssertionError(
                    f"execution entered input-overwritten startup bytes: "
                    f"IP={address:#06x}, bytes={sorted(current_bytes & input_overwrite_range)!r}"
                )
        if assert_ch_zero_at_generator:
            # The instruction immediately after INT 21h is MOV SI,input_buf+1.
            if address >= 2 and bytes(machine.mem_read(address - 2, 2)) == b"\xcd\x21":
                expected = dos_cx_before[0]
                actual = machine.reg_read(UC_X86_REG_CX)
                if expected is not None and actual != expected:
                    raise AssertionError(
                        f"DOS AH=0Ah changed CX: before={expected:#06x}, after={actual:#06x}"
                    )
                if actual & 0xFF00:
                    raise AssertionError(f"DOS AH=0Ah returned with CH nonzero: CX={actual:#06x}")
                dos_cx_before[0] = None
            # Recognize the first scan instruction for either register allocation:
            # MOV BP,board in v82 and MOV AL,[DI] in the DI-scanning variants.
            instruction = bytes(machine.mem_read(address, size))
            if instruction in (b"\xbd\x00\x7f", b"\x8a\x05"):
                cx = machine.reg_read(UC_X86_REG_CX)
                if cx & 0xFF00:
                    raise AssertionError(f"move generator entered with CH nonzero: CX={cx:#06x}")
                if assert_first_generator_cx_zero and generator_entries[0] == 0 and cx != 0:
                    raise AssertionError(
                        f"first move-generator entry must consume both coordinate conversions: CX={cx:#06x}"
                    )
                generator_entries[0] += 1
        # The Shogi ray loop's unsegmented MOV AL,[BX] must always address the
        # 10x13 mailbox, including its sentinel border. This catches 8-bit
        # offset wraparound in the v13 low-byte stepping experiment.
        if bytes(machine.mem_read(address, size)) == b"\x8a\x07":
            bx = machine.reg_read(UC_X86_REG_BX)
            if not board_base <= bx < board_base + 130:
                raise AssertionError(f"ray escaped mailbox: BX={bx:#06x}, IP={address:#06x}")

    def on_interrupt(machine, number, _data):
        if number == 0x20:
            exits.append("int20")
            machine.emu_stop()
            return
        if number == 0x29:
            output.append(machine.reg_read(UC_X86_REG_AX) & 0xFF)
            return
        if number != 0x21:
            raise AssertionError(f"unexpected interrupt {number:#x}")
        ah = (machine.reg_read(UC_X86_REG_AX) >> 8) & 0xFF
        dx = machine.reg_read(UC_X86_REG_DX)
        if ah == 0x09:
            pos = dx
            while True:
                ch = bytes(machine.mem_read(pos, 1))[0]
                if ch == ord("$"):
                    break
                output.append(ch)
                pos += 1
        elif ah == 0x0A:
            if assert_ch_zero_at_generator:
                dos_cx_before[0] = machine.reg_read(UC_X86_REG_CX)
            if board_setup is not None and not setup_applied[0]:
                if len(board_setup) != 130:
                    raise AssertionError(f"board_setup must be 130 bytes, got {len(board_setup)}")
                machine.mem_write(board_base, board_setup)
                setup_applied[0] = True
            try:
                line = next(key_lines)
            except StopIteration:
                line = b"q\r"
            line = line.rstrip(b"\n")
            if not line.endswith(b"\r"):
                line += b"\r"
            maximum = bytes(machine.mem_read(dx, 1))[0]
            if assert_input_in_consumed_code:
                if maximum != 5:
                    raise AssertionError(f"consumed-code input buffer max must be 5, got {maximum}")
                if not (LOAD <= dx < LOAD + len(image)):
                    raise AssertionError(f"consumed-code input buffer is outside COM image: DX={dx:#06x}")
                if bytes(machine.mem_read(dx, 1)) != b"\x05":
                    raise AssertionError(
                        f"input buffer must reuse opcode 05h at DX, got {bytes(machine.mem_read(dx, 1)).hex()}"
                    )
                if not input_started[0]:
                    overwritten = set(range(dx + 1, dx + 7))
                    missing = overwritten - executed_before_input
                    if missing:
                        raise AssertionError(
                            f"input would overwrite startup bytes not yet executed: {sorted(missing)!r}"
                        )
                    if dx not in executed_before_input:
                        raise AssertionError("reused ADD opcode was not executed before input")
                    input_overwrite_range.update(overwritten)
                    input_started[0] = True
            if assert_input_after_image:
                expected_buffer = LOAD + len(image) - 1
                if dx != expected_buffer:
                    raise AssertionError(
                        f"input buffer is not the last byte of the COM image: DX={dx:#06x}, expected={expected_buffer:#06x}"
                    )
                if maximum != 5:
                    raise AssertionError(f"relocated input buffer max length must be 5, got {maximum}")
            data = line[:-1][: max(0, maximum - 1)]
            machine.mem_write(dx + 1, bytes([len(data)]))
            machine.mem_write(dx + 2, data + b"\r")
        else:
            raise AssertionError(f"unsupported DOS function AH={ah:02x}")

    emu.hook_add(UC_HOOK_CODE, on_code)
    emu.hook_add(UC_HOOK_INTR, on_interrupt)
    emu.emu_start(LOAD, MEMORY_SIZE, timeout=2_000_000, count=2_000_000)
    if exits != ["int20"]:
        raise AssertionError(f"program did not exit through DOS: {exits}")
    # A successful computer reply is four USI coordinate characters and CRLF.
    replies = re.findall(rb"[1-9][a-i][1-9][a-i]\r\n", bytes(output))
    return bytes(output), replies, bytes(emu.mem_read(board_base, board_span))


def main(path: str, sentinel: int = 0x0F, mirrored_files: bool = False):
    out, replies, board = run(path, b"7g7f\r2g2f\rq\r")
    if len(replies) != 2:
        raise AssertionError(f"expected two computer replies, got {replies!r}; output={out!r}")
    for offset, value in enumerate(board):
        row, column = divmod(offset, 10)
        if not (2 <= row <= 10 and column < 9) and value != sentinel:
            raise AssertionError(
                f"mailbox sentinel corrupted at offset {offset}: {value:#04x} != {sentinel:#04x}"
            )
    human_squares = (86, 76, 81, 71) if mirrored_files else (82, 72, 87, 77)
    if tuple(board[i] for i in human_squares) != (0, 1, 0, 1):
        # The test does not assume the computer's chosen reply, but both human
        # pawn moves must have changed the human's original squares.
        raise AssertionError("human pawn moves were not applied to the internal board")

    if mirrored_files:
        # Open the bishop diagonal with a pawn move, then move the bishop one
        # square diagonally. This verifies the initial rook/bishop mirror mapping.
        out, replies, board = run(path, b"7g7f\r8h7g\rq\r")
        if len(replies) != 2:
            raise AssertionError(f"bishop diagonal move failed: {replies!r}; output={out!r}")
        bishop_source, bishop_target = (97, 86) if mirrored_files else (91, 82)
        if board[bishop_source] != 0 or board[bishop_target] != 27:
            raise AssertionError(f"bishop relocation mismatch: src={board[bishop_source]:#04x} dst={board[bishop_target]:#04x} source_index={bishop_source} target_index={bishop_target} output={out!r} replies={replies!r}")
        top_bishop, top_rook = (31, 37) if mirrored_files else (37, 31)
        if board[top_bishop] != 219 or board[top_rook] != 228:
            raise AssertionError("opponent rook/bishop initial squares are incorrect")
        out, replies, _ = run(path, b"0g1f\r7g7f\rq\r")
        if len(replies) != 1:
            raise AssertionError(f"out-of-range file coordinate was accepted: {replies!r}; output={out!r}")
    
    out, replies, _ = run(path, b"7g7e\r7g7f\rq\r")
    if len(replies) != 1:
        raise AssertionError(f"illegal human move was not rejected: {replies!r}; output={out!r}")

    out, replies, _ = run(path, b"q\r")
    if replies:
        raise AssertionError(f"single-character quit did not exit immediately: {replies!r}; output={out!r}")

    print(f"Reduced-rule DOS Shogi interaction tests passed; COM size={Path(path).stat().st_size} bytes")
    print("Scope limitation: no promotion, drops, hand pieces, king-safety, or checkmate rules.")

    # Exercise legal moves along both board edges and a king step. These cases
    # force the movement engine close to mailbox sentinels and guard against
    # 8-bit address wrap in the compact direction-step implementation.
    for move in (b"9g9f", b"1g1f", b"5i5h"):
        out, replies, _ = run(path, move + b"\rq\r")
        if len(replies) != 1:
            raise AssertionError(f"edge move {move!r} did not produce a computer reply: {out!r}")


if __name__ == "__main__":
    if len(sys.argv) not in (2, 3, 4):
        raise SystemExit("usage: shogi_minimal_game_test.py GAME.COM [SENTINEL] [mirror]")
    expected_sentinel = int(sys.argv[2], 0) if len(sys.argv) >= 3 else 0x0F
    mirrored_files = len(sys.argv) == 4 and sys.argv[3] == "mirror"
    if len(sys.argv) == 4 and not mirrored_files:
        raise SystemExit("fourth argument must be mirror")
    main(sys.argv[1], expected_sentinel, mirrored_files)
