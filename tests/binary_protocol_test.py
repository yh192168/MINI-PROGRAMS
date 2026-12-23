#!/usr/bin/env python3
import subprocess
import sys


def fail(message: str) -> None:
    raise SystemExit(message)


def encode_move(source: int, target: int, promote: bool = False) -> bytes:
    if not (0 <= source <= 80 and 0 <= target <= 80):
        raise ValueError("square is out of range")
    return bytes((source, target | (0x80 if promote else 0)))


def encode_drop(kind: int, target: int) -> bytes:
    if not (1 <= kind <= 7 and 0 <= target <= 80):
        raise ValueError("drop is out of range")
    return bytes((0x80 + kind - 1, target))


def valid_reply(reply: bytes) -> bool:
    if len(reply) != 2:
        return False
    first, second = reply
    if first == 0xFF and second == 0xFF:
        return True
    if first & 0x80:
        return first <= 0x86 and second <= 80
    return first <= 80 and (second & 0x7F) <= 80


def run_game(engine: str) -> None:
    process = subprocess.Popen(
        [engine],
        stdin=subprocess.PIPE,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
    )
    assert process.stdin is not None
    assert process.stdout is not None

    first_reply = process.stdout.read(2)
    if not valid_reply(first_reply) or first_reply == b"\xff\xff":
        process.kill()
        fail(f"invalid initial engine move: {first_reply!r}")

    # White plays 3c3d, then 8c8d from the orthodox starting position.
    for source, target in ((24, 33), (19, 28)):
        process.stdin.write(encode_move(source, target))
        process.stdin.flush()
        reply = process.stdout.read(2)
        if not valid_reply(reply):
            process.kill()
            fail(f"invalid engine reply: {reply!r}")
        if reply == b"\xff\xff":
            break

    # EOF ends the single-game process cleanly.
    process.stdin.close()
    return_code = process.wait(timeout=5)
    stderr = process.stderr.read() if process.stderr is not None else b""
    if return_code != 0:
        fail(f"engine exited with {return_code}: {stderr!r}")


def reject_illegal_input(engine: str) -> None:
    process = subprocess.Popen(
        [engine],
        stdin=subprocess.PIPE,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
    )
    assert process.stdin is not None
    assert process.stdout is not None

    initial = process.stdout.read(2)
    if not valid_reply(initial):
        process.kill()
        fail(f"invalid initial move before error test: {initial!r}")

    # Black/White cannot drop a pawn without having one in hand.
    process.stdin.write(encode_drop(1, 0))
    process.stdin.flush()
    process.stdin.close()
    code = process.wait(timeout=5)
    if code == 0:
        fail("engine accepted an illegal pawn drop with an empty hand")


def reject_illegal_board_move(engine: str) -> None:
    process = subprocess.Popen(
        [engine],
        stdin=subprocess.PIPE,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
    )
    assert process.stdin is not None
    assert process.stdout is not None

    initial = process.stdout.read(2)
    if not valid_reply(initial):
        process.kill()
        fail(f"invalid initial move before board-move rejection test: {initial!r}")

    # A pawn cannot move two ranks in one move (White's pawn starts on 24).
    process.stdin.write(encode_move(24, 42))
    process.stdin.flush()
    process.stdin.close()
    code = process.wait(timeout=5)
    stderr = process.stderr.read() if process.stderr is not None else b""
    if code == 0:
        fail("engine accepted an impossible two-rank pawn move")
    if code < 0:
        fail(f"engine terminated by signal during invalid-move test: {stderr!r}")


if __name__ == "__main__":
    engine = sys.argv[1] if len(sys.argv) > 1 else "./mini-shogi-binary"
    run_game(engine)
    reject_illegal_input(engine)
    reject_illegal_board_move(engine)
    print("Freestanding binary protocol tests passed.")
