#!/usr/bin/env python3
"""SM83-assembled Shogi selector; execute its shared opcode subset in Z80 model."""
from pathlib import Path
import hashlib
import random
import subprocess
import sys

from z80 import Z80Machine
from shogi_move_oracle import empty_board, expected_moves, start_position, SENTINEL

LOAD = 0x8000
RETURN = 0x0200
BOARD_BASE = 0x2000
BOARD = BOARD_BASE + 1
BOARD_BYTES = 130
CODE_BYTES = 11
TABLES = {
    1: (3, 1),
    2: (3, 1),
    3: (4, 2),
    4: (3, 5),
    5: (0, 6),
    6: (4, 4),
    7: (0, 4),
    8: (0, 8),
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
        if len(record) != length + 5:
            raise AssertionError(f"bad Intel HEX length on line {line_number}")
        if sum(record) & 0xff:
            raise AssertionError(f"bad Intel HEX checksum on line {line_number}")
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
    rel = build / "shogi-sm83.rel"
    ihex = build / "shogi-sm83.ihx"
    subprocess.run(
        ["sdasgb", "-plosgff", "-o", str(rel), source_path],
        check=True,
        capture_output=True,
        text=True,
    )
    try:
        result = subprocess.run(
            [
                "sdcc", "-msm83", "--no-std-crt0",
                "--code-loc", "0x8000", "--data-loc", "0xc000",
                "-o", str(ihex), str(rel),
            ],
            check=True,
            capture_output=True,
            text=True,
        )
    except subprocess.CalledProcessError as exc:
        raise RuntimeError(
            "SDCC link failed; stdout=" + repr(exc.stdout)
            + "; stderr=" + repr(exc.stderr)
        ) from exc
    if result.stdout:
        print(result.stdout)
    if result.stderr:
        print(result.stderr)
    memory = parse_ihex(ihex)
    addresses = sorted(memory)
    if not addresses:
        raise AssertionError("no linked bytes in Intel HEX")
    start = addresses[0]
    if start != LOAD:
        raise AssertionError(f"expected SM83 code at {LOAD:04x}, got {start:04x}")
    if addresses != list(range(start, start + 19)):
        raise AssertionError(f"expected one contiguous 19-byte SM83 image; addresses={addresses}")
    image = bytes(memory[address] for address in addresses)
    digest = hashlib.sha256(image).hexdigest()
    Path("build/shogi-sm83.bin").write_bytes(image)
    print(f"SM83 image: {len(image)} bytes; SHA-256 {digest}")
    return image, start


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


def execute(image: bytes, origin: int, board: bytearray, source: int, kind: int):
    machine = Z80Machine()
    machine.set_memory_block(origin, image)
    machine.set_memory_block(BOARD_BASE, b"\xff" + bytes(compact_board(board)))
    machine.set_memory_block(RETURN, b"\x76")
    machine.set_memory_block(0xfffe, RETURN.to_bytes(2, "little"))
    source_address = BOARD + source
    table_offset, count = TABLES[kind]
    machine.hl = source_address
    machine.c = (source_address - (10 if kind == 3 else 0)) & 0xff
    machine.de = origin + CODE_BYTES + table_offset
    machine.b = count
    machine.sp = 0xfffe
    machine.f = 0
    machine.pc = origin
    machine.ticks_to_stop = 100_000
    machine.run()
    if not machine.halted:
        raise AssertionError("SM83-compatible opcode subset did not return to HLT")
    return machine.hl, machine.b, machine.f


def check(image: bytes, origin: int, board: bytearray, source: int, label: str):
    kind = board[source]
    if kind not in range(1, 9):
        raise AssertionError(f"{label}: source must be a Black piece")
    got_hl, remaining, flags = execute(image, origin, board, source, kind)
    expected = [
        dst for src, dst in expected_moves(board, 0)
        if src == source
    ]
    found = bool(flags & 0x40)
    if not expected:
        # SM83 DEC B sets Z when the final count reaches zero. Therefore B,
        # not Z, is the no-move status after the loop exhausts its vectors.
        if remaining != 0:
            raise AssertionError(f"{label}: expected no move; B={remaining}")
        return
    if not found or remaining == 0:
        raise AssertionError(f"{label}: expected move; B={remaining}, Z={int(found)}")
    target = got_hl - BOARD
    if target not in expected:
        raise AssertionError(f"{label}: target {target} not in oracle {expected}")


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

    for kind in range(1, 9):
        for col in (0, 8):
            board = empty_board()
            source = 4 * 10 + col
            board[source] = kind
            check(image, origin, board, source, f"edge-{kind}-{col}")
            cases += 1

    for col in (0, 8):
        board = empty_board()
        source = 2 * 10 + col
        board[source] = 3
        check(image, origin, board, source, f"knight-top-corner-{col}")
        cases += 1

    rng = random.Random(0x5A83)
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

    print(f"SM83 selector passed: {len(image)} bytes; {cases} oracle cases.")
    

if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: sm83_single_source_test.py SOURCE.s")
    main(sys.argv[1])
