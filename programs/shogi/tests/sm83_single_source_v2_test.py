#!/usr/bin/env python3
"""SM83 V2 Shogi selector: assemble and execute its exact opcode subset."""
from pathlib import Path
import hashlib
import random
import subprocess
import sys

from shogi_move_oracle import empty_board, expected_moves, start_position, SENTINEL

LOAD = 0x8000
RETURN = 0x0200
BOARD_BASE = 0x2000
BOARD = BOARD_BASE + 1
CODE_BYTES = 10
EXPECTED_IMAGE = bytes.fromhex(
    "2a 81 5f 1a b7 c8 05 20 f7 c9 "
    "ff 01 0a f6 f5 f7 09 0b eb ed"
)
TABLES = {
    1: (3, 1), 2: (3, 1), 3: (8, 2), 4: (3, 5),
    5: (0, 6), 6: (4, 4), 7: (0, 4), 8: (0, 8),
}


def parse_ihex(path: Path) -> dict[int, int]:
    memory: dict[int, int] = {}
    upper = 0
    for line_number, raw in enumerate(path.read_text().splitlines(), 1):
        line = raw.strip()
        if not line:
            continue
        if not line.startswith(":"):
            raise AssertionError(f"invalid Intel HEX line {line_number}")
        record = bytes.fromhex(line[1:])
        length = record[0]
        address = (record[1] << 8) | record[2]
        kind = record[3]
        data = record[4:4 + length]
        if len(record) != length + 5 or (sum(record) & 0xff):
            raise AssertionError(f"bad Intel HEX record on line {line_number}")
        if kind == 0:
            start = upper + address
            for offset, value in enumerate(data):
                target = start + offset
                if target in memory:
                    raise AssertionError(f"overlapping Intel HEX at {target:06x}")
                memory[target] = value
        elif kind == 1:
            break
        elif kind == 4:
            upper = int.from_bytes(data, "big") << 16
        elif kind in (2, 3, 5):
            continue
        else:
            raise AssertionError(f"unsupported Intel HEX record {kind}")
    return memory


def assemble(source_path: str) -> tuple[bytes, int]:
    build = Path("build")
    build.mkdir(exist_ok=True)
    rel = build / "shogi-sm83-v2.rel"
    ihex = build / "shogi-sm83-v2.ihx"
    subprocess.run(
        ["sdasgb", "-plosgff", "-o", str(rel), source_path],
        check=True, capture_output=True, text=True,
    )
    subprocess.run(
        [
            "sdcc", "-msm83", "--no-std-crt0",
            "--code-loc", "0x8000", "--data-loc", "0xc000",
            "-o", str(ihex), str(rel),
        ],
        check=True, capture_output=True, text=True,
    )
    memory = parse_ihex(ihex)
    addresses = sorted(memory)
    if addresses != list(range(LOAD, LOAD + len(EXPECTED_IMAGE))):
        raise AssertionError(
            f"expected one contiguous {len(EXPECTED_IMAGE)}-byte image at "
            f"{LOAD:04x}; got {addresses[:5]}...{addresses[-5:] if addresses else []}"
        )
    image = bytes(memory[address] for address in addresses)
    if image != EXPECTED_IMAGE:
        raise AssertionError(
            f"unexpected SM83 bytes: {image.hex(' ')}; "
            f"expected {EXPECTED_IMAGE.hex(' ')}"
        )
    Path("build/shogi-sm83-v2.bin").write_bytes(image)
    print(f"SM83 V2 image: {len(image)} bytes; SHA-256 {hashlib.sha256(image).hexdigest()}")
    return image, LOAD


def compact_board(board: bytearray) -> bytearray:
    result = bytearray(board)
    for index, value in enumerate(result):
        if value == SENTINEL:
            result[index] = 0xff
        elif value == 0 or value & 0x80:
            result[index] = 0
        else:
            result[index] = value
    return result


def execute(image: bytes, origin: int, board: bytearray,
            source: int, kind: int):
    memory = bytearray(0x10000)
    memory[origin:origin + len(image)] = image
    memory[BOARD_BASE:BOARD_BASE + 1 + len(board)] = (
        b"\xff" + bytes(compact_board(board))
    )
    memory[RETURN] = 0x76  # HALT after RET
    memory[0xfffe:0x10000] = RETURN.to_bytes(2, "little")

    table_offset, count = TABLES[kind]
    a = b = c = d = e = 0
    b = count
    c = (BOARD + source) & 0xff
    d = (BOARD >> 8) & 0xff
    hl = origin + CODE_BYTES + table_offset
    sp = 0xfffe
    pc = origin
    z = 0

    for steps in range(1000):
        opcode = memory[pc]
        pc += 1
        if opcode == 0x2a:          # LD A,(HL+)
            a = memory[hl]
            hl = (hl + 1) & 0xffff
        elif opcode == 0x81:        # ADD A,C
            a = (a + c) & 0xff
        elif opcode == 0x5f:        # LD E,A
            e = a
        elif opcode == 0x1a:        # LD A,(DE)
            a = memory[(d << 8) | e]
        elif opcode == 0xb7:        # OR A
            z = int(a == 0)
        elif opcode == 0xc8:        # RET Z
            if z:
                pc = memory[sp] | (memory[(sp + 1) & 0xffff] << 8)
                sp = (sp + 2) & 0xffff
        elif opcode == 0x05:        # DEC B
            b = (b - 1) & 0xff
            z = int(b == 0)
        elif opcode == 0x20:        # JR NZ,e
            displacement = memory[pc]
            pc += 1
            if not z:
                pc = (pc + (displacement - 256 if displacement & 0x80
                            else displacement)) & 0xffff
        elif opcode == 0xc9:        # RET
            pc = memory[sp] | (memory[(sp + 1) & 0xffff] << 8)
            sp = (sp + 2) & 0xffff
        elif opcode == 0x76:        # HALT
            return (d << 8) | e, b, z, steps + 1
        else:
            raise AssertionError(f"unknown SM83 opcode {opcode:02x} at {pc - 1:04x}")
    raise AssertionError("SM83 selector did not return")


def check(image: bytes, origin: int, board: bytearray,
          source: int, label: str):
    kind = board[source]
    if kind not in range(1, 9):
        raise AssertionError(f"{label}: source must be a Black piece")
    target_address, remaining, zero, _steps = execute(
        image, origin, board, source, kind
    )
    expected = [
        dst for src, dst in expected_moves(board, 0)
        if src == source
    ]
    if not expected:
        if remaining != 0:
            raise AssertionError(
                f"{label}: expected no move; B={remaining}, Z={zero}"
            )
        return
    if remaining == 0 or not zero:
        raise AssertionError(
            f"{label}: expected a move; B={remaining}, Z={zero}"
        )
    target = target_address - BOARD
    if target not in expected:
        raise AssertionError(
            f"{label}: target {target} not in independent oracle {expected}"
        )
    value = board[target]
    if value not in (0, 0x80) and not (0x81 <= value <= 0x88):
        raise AssertionError(f"{label}: returned blocked target {target}")


def main(source_path: str):
    image, origin = assemble(source_path)
    cases = 0

    board = start_position()
    check(image, origin, board, 80, "start-pawn")
    cases += 1
    check(image, origin, board, 100, "start-lance")
    cases += 1

    for kind in range(1, 9):
        board = empty_board()
        source = 6 * 10 + 5
        board[source] = kind
        check(image, origin, board, source, f"piece-kind-{kind}")
        cases += 1

    board = empty_board()
    source = 6 * 10 + 5
    board[source] = 3
    for delta in (-11, -10, -9, -1, 1, 9, 10, 11, -21, -19):
        board[source + delta] = 1
    check(image, origin, board, source, "all-targets-blocked")
    cases += 1

    rng = random.Random(0x5A84)
    for index in range(60):
        board = empty_board()
        row = rng.randrange(3, 10)
        col = rng.randrange(1, 8)
        source = row * 10 + col
        kind = rng.randrange(1, 9)
        board[source] = kind
        for _ in range(rng.randrange(1, 30)):
            r = rng.randrange(2, 11)
            c = rng.randrange(0, 9)
            pos = r * 10 + c
            if pos == source:
                continue
            other = rng.randrange(1, 9)
            side = rng.randrange(2)
            board[pos] = other | (0x80 if side else 0)
        check(image, origin, board, source, f"random-{index}")
        cases += 1

    print(f"SM83 V2 selector passed: {len(image)} bytes; {cases} oracle cases.")


if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: sm83_single_source_v2_test.py SOURCE.s")
    main(sys.argv[1])
