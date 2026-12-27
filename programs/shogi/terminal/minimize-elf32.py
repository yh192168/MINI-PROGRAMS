#!/usr/bin/env python3
"""Trim non-loadable ELF32 section metadata from a single-PT_LOAD executable."""
import pathlib
import struct
import sys

def main(path: str) -> None:
    p = pathlib.Path(path)
    data = bytearray(p.read_bytes())
    if len(data) < 52 or data[:4] != b"\x7fELF" or data[4:6] != b"\x01\x01":
        raise SystemExit("expected little-endian ELF32")
    etype, machine = struct.unpack_from("<HH", data, 16)
    if etype != 2 or machine != 3:
        raise SystemExit("expected i386 ET_EXEC")
    phoff = struct.unpack_from("<I", data, 28)[0]
    ehsize, phentsize, phnum = struct.unpack_from("<HHH", data, 40)
    if ehsize != 52 or phentsize != 32 or phnum != 1:
        raise SystemExit("expected exactly one ELF32 program header")
    end_ph = phoff + phentsize
    if end_ph > len(data):
        raise SystemExit("truncated program header")
    ph = data[phoff:end_ph]
    ptype, poff, _, _, filesz = struct.unpack_from("<IIIII", ph, 0)
    end = poff + filesz
    if ptype != 1 or poff != 0 or end < end_ph or end > len(data):
        raise SystemExit("PT_LOAD must cover ELF header and the entire file image")
    struct.pack_into("<I", data, 32, 0)
    struct.pack_into("<HHH", data, 46, 0, 0, 0)
    p.write_bytes(data[:end])
    print(f"ELF32 metadata trimmed: {len(data)} -> {end} bytes")

if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: minimize-elf32.py FILE")
    main(sys.argv[1])
