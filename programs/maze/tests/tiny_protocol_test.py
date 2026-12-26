#!/usr/bin/env python3
"""Independent deterministic oracle and structural checks for 8x8 mazes."""
import random
import subprocess
import sys

N, E, S, W = 1, 2, 4, 8
MASK = 0xFFFFFFFF
ZERO_SEED = 0x6D2B79F5

def generate(seed):
    state = seed or ZERO_SEED
    openings = [0] * 64
    visited = [False] * 64
    stack = [0]
    visited[0] = True

    def random32():
        nonlocal state
        x = state
        x ^= (x << 13) & MASK
        x ^= x >> 17
        x ^= (x << 5) & MASK
        state = x & MASK
        return state

    while stack:
        cell = stack[-1]
        x, y = cell & 7, cell >> 3
        directions = []
        if y and not visited[cell - 8]:
            directions.append((N, cell - 8, S))
        if x < 7 and not visited[cell + 1]:
            directions.append((E, cell + 1, W))
        if y < 7 and not visited[cell + 8]:
            directions.append((S, cell + 8, N))
        if x and not visited[cell - 1]:
            directions.append((W, cell - 1, E))
        if not directions:
            stack.pop()
            continue
        direction, nxt, opposite = directions[random32() % len(directions)]
        openings[cell] |= direction
        openings[nxt] |= opposite
        visited[nxt] = True
        stack.append(nxt)
    return bytes(openings)

def verify(maze):
    assert len(maze) == 64
    assert all((v & 0xF0) == 0 for v in maze)
    edges = 0
    for cell, mask in enumerate(maze):
        x, y = cell & 7, cell >> 3
        assert y or not (mask & N)
        assert x < 7 or not (mask & E)
        assert y < 7 or not (mask & S)
        assert x or not (mask & W)
        if mask & N:
            assert maze[cell - 8] & S
        if mask & E:
            assert maze[cell + 1] & W
        if mask & S:
            assert maze[cell + 8] & N
        if mask & W:
            assert maze[cell - 1] & E
        edges += mask.bit_count()
    assert edges == 126

    seen = {0}
    todo = [0]
    while todo:
        cell = todo.pop()
        x, y = cell & 7, cell >> 3
        mask = maze[cell]
        neighbors = (
            (N, cell - 8 if y else -1),
            (E, cell + 1 if x < 7 else -1),
            (S, cell + 8 if y < 7 else -1),
            (W, cell - 1 if x else -1),
        )
        for bit, nxt in neighbors:
            if mask & bit and nxt not in seen:
                seen.add(nxt)
                todo.append(nxt)
    assert len(seen) == 64

def run(exe, packet):
    return subprocess.run([exe], input=packet, stdout=subprocess.PIPE,
                          stderr=subprocess.PIPE, check=False)

def main(exe):
    seeds = [0, 1, 2, 3, 0xFFFFFFFF, 0x6D2B79F5, 0x12345678]
    rng = random.Random(0x192)
    seeds.extend(rng.getrandbits(32) for _ in range(128))
    for i, seed in enumerate(seeds):
        packet = seed.to_bytes(4, "little")
        result = run(exe, packet)
        expected = generate(seed)
        if result.returncode != 0 or result.stdout != expected:
            raise AssertionError(
                f"seed {seed:08x}: rc={result.returncode}, "
                f"expected={expected.hex()}, got={result.stdout.hex()}"
            )
        verify(result.stdout)

    for malformed in (b"", b"\0", b"\0\0\0"):
        result = run(exe, malformed)
        if result.returncode == 0 or result.stdout:
            raise AssertionError(f"short input accepted: {malformed!r}")
    extra = (1).to_bytes(4, "little") + b"ignored"
    result = run(exe, extra)
    if result.returncode != 0 or result.stdout != generate(1):
        raise AssertionError("trailing-input policy mismatch")

    print(f"Maze tiny protocol: PASS ({len(seeds)} seeded perfect mazes, 3 short inputs)")
if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: tiny_protocol_test.py EXECUTABLE")
    main(sys.argv[1])
