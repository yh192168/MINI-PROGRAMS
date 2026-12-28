#!/usr/bin/env python3
"""Strip ELF section-table metadata while retaining all PT_LOAD segments and PHDRs."""
from __future__ import annotations
import pathlib
import struct
import sys

def trim(path: str) -> tuple[int, int]:
    p = pathlib.Path(path)
    data = bytearray(p.read_bytes())
    if len(data) < 52 or data[:4] != b"\x7fELF" or data[5] != 1:
        raise SystemExit("expected little-endian ELF")
    cls = data[4]
    if cls == 2:
        if len(data) < 64:
            raise SystemExit("truncated ELF64 header")
        etype, machine = struct.unpack_from("<HH", data, 16)
        phoff = struct.unpack_from("<Q", data, 32)[0]
        ehsize, phentsize, phnum = struct.unpack_from("<HHH", data, 52)
        if (ehsize, phentsize) != (64, 56):
            raise SystemExit("unexpected ELF64 header sizes")
        fmt = "<IIQQQQQQ"
        ph_size = 56
        shoff_offset, shfields_offset = 40, 58
    elif cls == 1:
        etype, machine = struct.unpack_from("<HH", data, 16)
        phoff = struct.unpack_from("<I", data, 28)[0]
        ehsize, phentsize, phnum = struct.unpack_from("<HHH", data, 40)
        if (ehsize, phentsize) != (52, 32):
            raise SystemExit("unexpected ELF32 header sizes")
        fmt = "<IIIIIIII"
        ph_size = 32
        shoff_offset, shfields_offset = 32, 46
    else:
        raise SystemExit("unsupported ELF class")
    if etype != 2 or phnum < 2 or phentsize != ph_size:
        raise SystemExit("expected ET_EXEC with at least two program headers")
    expected_machine = 62 if cls == 2 else 3
    if machine != expected_machine:
        raise SystemExit("unexpected ELF machine type")
    ph_end = phoff + phentsize * phnum
    if ph_end > len(data):
        raise SystemExit("truncated program-header table")
    ends = []
    loads = 0
    for i in range(phnum):
        off = phoff + i * phentsize
        ph = struct.unpack_from(fmt, data, off)
        ptype = ph[0]
        if cls == 2:
            poff, filesz = ph[2], ph[5]
        else:
            poff, filesz = ph[1], ph[4]
        if ptype == 1:  # PT_LOAD
            if poff + filesz > len(data):
                raise SystemExit("PT_LOAD extends beyond file")
            ends.append(poff + filesz)
            loads += 1
    if not loads or not ends:
        raise SystemExit("no file-backed PT_LOAD segment")
    end = max(max(ends), ph_end)
    if end > len(data):
        raise SystemExit("invalid load-segment extent")
    struct.pack_into("<Q" if cls == 2 else "<I", data, shoff_offset, 0)
    struct.pack_into("<HHH", data, shfields_offset, 0, 0, 0)
    old = len(data)
    p.write_bytes(data[:end])
    return old, end

if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: minimize-elf-for-upx.py FILE")
    old, new = trim(sys.argv[1])
    print(f"non-loadable ELF metadata removed: {old} -> {new} bytes")
