#!/usr/bin/env python3
"""Move the Othello direction table into the unspecified ELF p_paddr field.

This is a Linux x86-64 ET_EXEC size experiment, not a generic ELF rewrite.
System V leaves p_paddr unspecified for application executables; the Linux
userspace loader maps PT_LOAD using p_offset/p_vaddr/p_filesz/p_memsz.
"""
from __future__ import annotations

import pathlib
import struct
import sys

TABLE = bytes((8, 39, 73, 49, 65, 57, 24, 87))
NEW_REFERENCE = b"\x8a\x86\x58\x00\x40\x00"


def main(filename: str) -> None:
    path = pathlib.Path(filename)
    data = bytearray(path.read_bytes())

    table_offset = len(data) - len(TABLE)
    if len(data) not in (416, 424) or data[-len(TABLE):] != TABLE:
        raise SystemExit("expected a compact Othello table-shift ELF with its table at EOF")
    if data[:7] != b"\x7fELF\x02\x01\x01":
        raise SystemExit("expected little-endian ELF64")
    if struct.unpack_from("<HH", data, 16) != (2, 62):
        raise SystemExit("expected x86-64 ET_EXEC")
    phoff = struct.unpack_from("<Q", data, 32)[0]
    ehsize, phentsize, phnum = struct.unpack_from("<HHH", data, 52)
    if (phoff, ehsize, phentsize, phnum) != (64, 64, 56, 1):
        raise SystemExit("expected one ELF64 program header at offset 64")

    ph = phoff
    p_type = struct.unpack_from("<I", data, ph)[0]
    p_offset, p_vaddr, p_paddr, p_filesz, p_memsz = struct.unpack_from(
        "<QQQQQ", data, ph + 8
    )
    if (
        p_type != 1 or p_offset != 0 or p_vaddr != 0x400000 or
        p_paddr not in (0, p_vaddr) or
        p_filesz != len(data) or p_memsz != len(data)
    ):
        raise SystemExit("unexpected PT_LOAD layout or p_paddr value")

    old_reference = b"\x8a\x86" + struct.pack("<I", 0x400000 + table_offset)
    if data.count(old_reference) != 1:
        raise SystemExit("expected exactly one absolute direction-table reference")

    # ELF64_Phdr.p_paddr occupies file bytes 88..95. For a conventional
    # System V process image this field is unspecified and Linux maps the
    # PT_LOAD using p_offset and p_vaddr, so these 8 bytes are addressable
    # in the mapped header at 0x400058.
    data[ph + 24:ph + 32] = TABLE
    data[data.index(old_reference):data.index(old_reference) + len(old_reference)] = NEW_REFERENCE
    data[-len(TABLE):] = b""
    struct.pack_into("<Q", data, ph + 32, len(data))
    struct.pack_into("<Q", data, ph + 40, len(data))

    path.write_bytes(data)
    print(f"ELF p_paddr direction-table embedding: {len(data) + len(TABLE)} -> {len(data)} bytes")


if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: embed_direction_table.py EXECUTABLE")
    main(sys.argv[1])
