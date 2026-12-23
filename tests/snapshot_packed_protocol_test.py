#!/usr/bin/env python3
import subprocess
import sys

from snapshot_protocol_test import start_snapshot


def fail(message: str) -> None:
    raise SystemExit(message)


def pack_snapshot(snapshot: bytes) -> bytes:
    if len(snapshot) != 96:
        raise ValueError("internal snapshot must be 96 bytes")
    accumulator = 0
    bit_count = 0
    output = bytearray()

    # All 96 fields fit their assigned five-/one-bit representation.
    for square_code in snapshot[:81]:
        if square_code > 31:
            raise ValueError("piece code does not fit five bits")
        accumulator |= square_code << bit_count
        bit_count += 5
        while bit_count >= 8:
            output.append(accumulator & 0xFF)
            accumulator >>= 8
            bit_count -= 8

    for hand_count in snapshot[81:95]:
        if hand_count > 31:
            raise ValueError("hand count does not fit five bits")
        accumulator |= hand_count << bit_count
        bit_count += 5
        while bit_count >= 8:
            output.append(accumulator & 0xFF)
            accumulator >>= 8
            bit_count -= 8

    side = snapshot[95]
    if side > 1:
        raise ValueError("side-to-move does not fit one bit")
    accumulator |= side << bit_count
    bit_count += 1
    while bit_count >= 8:
        output.append(accumulator & 0xFF)
        accumulator >>= 8
        bit_count -= 8
    if bit_count:
        output.append(accumulator & 0xFF)

    if len(output) != 60:
        raise AssertionError(f"packed snapshot is {len(output)} bytes, not 60")
    return bytes(output)


def run(engine: str, mode: str) -> None:
    black = start_snapshot(0)
    white = start_snapshot(1)

    hand_position = bytearray(black)
    hand_position[18] = 0
    hand_position[81] = 1

    promoted_position = bytearray(black)
    promoted_position[74] = 12  # Black promoted silver.

    valid = [black, white, bytes(hand_position), bytes(promoted_position)]
    packed = [pack_snapshot(item) for item in valid]

    if mode == "strict":
        bad_material = bytearray(black)
        bad_material[18] = 0
        bad_piece = bytearray(black)
        bad_piece[0] = 31  # Invalid piece type 15.
        bad_king = bytearray(black)
        bad_king[4] = 0
        packed.extend(pack_snapshot(bytes(item))
                      for item in (bad_material, bad_piece, bad_king))

    result = subprocess.run(
        [engine],
        input=b"".join(packed),
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        check=False,
        timeout=5,
    )
    if result.returncode != 0:
        fail(f"packed snapshot engine exited {result.returncode}: {result.stderr!r}")

    expected = [
        bytes((54, 45)),
        bytes((0, 9)),
        bytes((54, 45)),
        bytes((54, 45)),
    ]
    if mode == "strict":
        expected.extend([b"\xfe\xff"] * 3)
    if result.stdout != b"".join(expected):
        fail(f"unexpected packed snapshot replies: {result.stdout!r}")

    print(f"Freestanding packed snapshot tests passed ({mode}).")


if __name__ == "__main__":
    main_engine = sys.argv[1] if len(sys.argv) > 1 else "./mini-shogi-snapshot-packed"
    main_mode = sys.argv[2] if len(sys.argv) > 2 else "strict"
    run(main_engine, main_mode)
