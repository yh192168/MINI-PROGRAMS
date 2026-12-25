#!/usr/bin/env python3
"""Remove non-loadable ELF section metadata from the tiny executable."""
import pathlib
import struct
import sys


def main(path: str) -> None:
    p = pathlib.Path(path)
    data = bytearray(p.read_bytes())
    if len(data) < 64 or data[:4] != b"\x7fELF" or data[4:6] != b"\x02\x01":
        raise SystemExit("expected a little-endian ELF64 file")
    etype, machine = struct.unpack_from("<HH", data, 16)
    if (etype, machine) != (2, 62):
        raise SystemExit("expected an x86-64 ET_EXEC image")
    phoff = struct.unpack_from("<Q", data, 32)[0]
    ehsize, phentsize, phnum = struct.unpack_from("<HHH", data, 52)
    if ehsize != 64 or phentsize != 56 or phnum != 1:
        raise SystemExit("expected one ELF64 program header")
    if phoff + phentsize * phnum > len(data):
        raise SystemExit("truncated program-header table")
    ph = data[phoff:phoff + phentsize]
    ptype = struct.unpack_from("<I", ph, 0)[0]
    poff = struct.unpack_from("<Q", ph, 8)[0]
    filesz = struct.unpack_from("<Q", ph, 32)[0]
    end = poff + filesz
    if ptype != 1 or poff != 0 or end > len(data) or end < phoff + phentsize * phnum:
        raise SystemExit("expected one PT_LOAD covering the ELF and program headers")
    struct.pack_into("<Q", data, 40, 0)
    struct.pack_into("<HHH", data, 58, 0, 0, 0)
    p.write_bytes(data[:end])
    print(f"ELF section metadata removed: {len(data)} -> {end} bytes")


if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: minimize_elf.py EXECUTABLE")
    main(sys.argv[1])
