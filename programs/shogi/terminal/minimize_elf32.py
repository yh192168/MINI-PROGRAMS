#!/usr/bin/env python3
"""Trim non-loadable section metadata from a one-segment i386 ELF executable."""
from __future__ import annotations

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
    if phoff + phentsize * phnum > len(data):
        raise SystemExit("truncated program-header table")

    ptype, poff, _vaddr, _paddr, filesz = struct.unpack_from("<IIIII", data, phoff)
    end = poff + filesz
    if ptype != 1 or poff != 0 or end > len(data) or end < phoff + phentsize * phnum:
        raise SystemExit("expected one PT_LOAD covering the ELF and program headers")

    struct.pack_into("<I", data, 32, 0)       # e_shoff
    struct.pack_into("<HHH", data, 46, 0, 0, 0)  # section size/count/name index
    p.write_bytes(data[:end])
    print(f"ELF32 section metadata removed: {len(data)} -> {end} bytes")


if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: minimize_elf32.py EXECUTABLE")
    main(sys.argv[1])
