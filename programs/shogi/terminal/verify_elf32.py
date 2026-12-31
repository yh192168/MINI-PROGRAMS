#!/usr/bin/env python3
"""Validate the measured ELF32 i386 single-PT_LOAD executable contract."""
import pathlib
import struct
import sys


def main(path: str) -> None:
    data = pathlib.Path(path).read_bytes()
    if len(data) < 84 or data[:6] != bytes((0x7F, 0x45, 0x4C, 0x46, 1, 1)):
        raise SystemExit("expected ELF32 little-endian header")
    etype, machine = struct.unpack_from("<HH", data, 16)
    if etype != 2 or machine != 3:
        raise SystemExit(f"expected ET_EXEC/i386, got type={etype}, machine={machine}")
    phoff = struct.unpack_from("<I", data, 28)[0]
    ehsize, phentsize, phnum = struct.unpack_from("<HHH", data, 40)
    if (ehsize, phentsize, phnum) != (52, 32, 1):
        raise SystemExit(
            f"expected ELF32 header with one phdr, got {ehsize}/{phentsize}/{phnum}"
        )
    if phoff + phentsize > len(data):
        raise SystemExit("truncated program header")
    ptype, poff, _vaddr, _paddr, filesz = struct.unpack_from(
        "<IIIII", data, phoff
    )
    if ptype != 1 or poff != 0 or filesz > len(data) or filesz < phoff + phentsize:
        raise SystemExit("expected one PT_LOAD covering header and program header")
    print(f"ELF32 i386 ET_EXEC: one PT_LOAD, file={len(data)} B, load={filesz} B")


if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: verify_elf32.py EXECUTABLE")
    main(sys.argv[1])
