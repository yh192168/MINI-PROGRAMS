#!/usr/bin/env python3
"""Remove non-loadable section metadata from a one-segment little-endian ELF32 i386 executable."""
import pathlib
import struct
import sys

def main(path: str) -> None:
    p = pathlib.Path(path)
    data = bytearray(p.read_bytes())
    if len(data) < 52 or data[:4] != b"\x7fELF" or data[4:6] != b"\x01\x01":
        raise SystemExit("expected a little-endian ELF32 file")
    etype, machine = struct.unpack_from("<HH", data, 16)
    if (etype, machine) != (2, 3):
        raise SystemExit("expected an i386 ET_EXEC image")
    phoff = struct.unpack_from("<I", data, 28)[0]
    ehsize, phentsize, phnum = struct.unpack_from("<HHH", data, 40)
    if ehsize != 52 or phentsize != 32 or phnum != 1:
        raise SystemExit("expected one ELF32 program header")
    end_ph = phoff + phentsize * phnum
    if end_ph > len(data):
        raise SystemExit("truncated program-header table")
    ph = data[phoff:end_ph]
    ptype, poff, _, _, filesz = struct.unpack_from("<IIIII", ph, 0)
    end = poff + filesz
    if ptype != 1 or poff != 0 or end > len(data) or end < end_ph:
        raise SystemExit("expected one PT_LOAD covering the ELF and program headers")
    struct.pack_into("<I", data, 32, 0)
    struct.pack_into("<HHH", data, 46, 0, 0, 0)
    p.write_bytes(data[:end])
    print(f"ELF32 section metadata removed: {len(data)} -> {end} bytes")

if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: minimize-elf32.py EXECUTABLE")
    main(sys.argv[1])
