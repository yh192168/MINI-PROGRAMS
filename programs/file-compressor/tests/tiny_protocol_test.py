#!/usr/bin/env python3
"""Independent PackBits-style RLE oracle and binary-protocol tests."""
import random
import subprocess
import sys

def pack(data):
    out = bytearray([len(data)])
    i = 0
    while i < len(data):
        run = 1
        while run < 128 and i + run < len(data) and data[i + run] == data[i]:
            run += 1
        if run >= 3:
            out.extend((0x80 | (run - 1), data[i]))
            i += run
        else:
            start = i
            i += run
            while i < len(data) and i - start < 128:
                run = 1
                while run < 128 and i + run < len(data) and data[i + run] == data[i]:
                    run += 1
                if run >= 3:
                    break
                run = min(run, 128 - (i - start))
                i += run
            chunk = data[start:i]
            out.append(len(chunk) - 1)
            out.extend(chunk)
    return bytes(out)

def unpack(packet):
    if not packet:
        raise ValueError("missing uncompressed length")
    expected = packet[0]
    if expected > 127:
        raise ValueError("invalid output length")
    result = bytearray()
    i = 1
    while i < len(packet):
        control = packet[i]
        i += 1
        count = (control & 127) + 1
        if len(result) + count > expected:
            raise ValueError("output overrun")
        if control & 128:
            if i >= len(packet):
                raise ValueError("missing repeat byte")
            result.extend(bytes([packet[i]]) * count)
            i += 1
        else:
            if i + count > len(packet):
                raise ValueError("short literal")
            result.extend(packet[i:i+count])
            i += count
    if len(result) != expected:
        raise ValueError("wrong expanded size")
    return bytes(result)

def run(exe, packet):
    return subprocess.run([exe], input=packet, stdout=subprocess.PIPE,
                          stderr=subprocess.PIPE, check=False, timeout=5)

def check(exe, data):
    encoded = pack(data)
    packet = bytes([0, len(data)]) + data
    result = run(exe, packet)
    expected = bytes([len(encoded)]) + encoded
    if result.returncode != 0 or result.stdout != expected:
        raise AssertionError("compressed output mismatch")

    packet = bytes([1, len(encoded)]) + encoded
    result = run(exe, packet)
    expected = bytes([len(data)]) + data
    if result.returncode != 0 or result.stdout != expected:
        raise AssertionError("decompressed output mismatch")

def main(exe):
    cases = [
        b"", b"A", b"AA", b"AAA", b"A" * 127,
        bytes(range(127)),
        (b"AAAABBBCCXYZ" * 10)[:127],
        bytes([0, 255, 0, 255, 0, 255]),
    ]
    rng = random.Random(0x192)
    for _ in range(300):
        length = rng.randrange(128)
        alphabet = rng.choice((2, 4, 16, 256))
        cases.append(bytes(rng.randrange(alphabet) for _ in range(length)))
    for data in cases:
        check(exe, data)

    malformed = [
        b"", b"\x00", b"\x02\x80", b"\x00\x80",
        b"\x01\x00", b"\x01\x02\x00\x01",
        b"\x01\x02\x80\x01"
    ]
    for packet in malformed:
        result = run(exe, packet)
        if result.returncode == 0 or result.stdout:
            raise AssertionError(f"malformed packet accepted: {packet.hex()}")
    oversized = run(exe, bytes([0, 128]) + bytes(128))
    if oversized.returncode == 0 or oversized.stdout:
        raise AssertionError("oversized raw input accepted")

    trailing = run(exe, bytes([0, 3]) + b"AAAextra")
    if trailing.returncode != 0:
        raise AssertionError("trailing input rejected")
    print(f"RLE tiny protocol: PASS ({len(cases)} round trips, malformed inputs)")
if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: tiny_protocol_test.py EXECUTABLE")
    main(sys.argv[1])
