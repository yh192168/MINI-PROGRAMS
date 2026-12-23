#!/usr/bin/env python3
import sys

from snapshot_protocol_test import request, start_snapshot


def fail(message: str) -> None:
    raise SystemExit(message)


def main(engine: str) -> None:
    black = start_snapshot(0)
    white = start_snapshot(1)

    # A captured White pawn is in Black's hand; total material remains 40.
    hand_position = bytearray(black)
    hand_position[18] = 0
    hand_position[81] = 1

    # Black's silver has promoted. It still represents one silver in the
    # original material set; this position is supplied as a valid snapshot.
    promoted_position = bytearray(black)
    promoted_position[74] = 12  # PRO_SILVER

    replies = request(
        engine,
        [black, white, bytes(hand_position), bytes(promoted_position)],
    )
    expected = [bytes((54, 45)), bytes((0, 9)), bytes((54, 45)), bytes((54, 45))]
    if replies != expected:
        fail(f"unexpected responses for trusted valid snapshots: {replies!r}")

    print("Freestanding trusted-snapshot protocol tests passed.")


if __name__ == "__main__":
    main(sys.argv[1] if len(sys.argv) > 1 else "./mini-shogi-snapshot-trusted-input")
