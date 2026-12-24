#!/usr/bin/env python3
"""Wrap an uncompressed i386 body in the overlapped 64-byte ELF32 layout.

The code begins at file offset 64 and at the requested entry address.
The sole PT_LOAD begins at file offset 52 and virtual address entry-12, so
the final 12 bytes of the program header are mapped immediately before code.
Both offsets have the same 4-KiB page displacement (52).
"""
from __future__ import annotations

import hashlib
import pathlib
import struct
import sys

HEADER_BYTES = 64
SEGMENT_OFFSET = 52
ENTRY_OFFSET = 64
PAGE_SIZE = 4096


def main() -> None:
    if len(sys.argv) != 5:
        raise SystemExit(
            "usage: pack_raw_body_elf32.py BODY_RAW ENTRY BSS_END OUTPUT"
        )

    body_path = pathlib.Path(sys.argv[1])
    entry = int(sys.argv[2], 0)
    bss_end = int(sys.argv[3], 0)
    output_path = pathlib.Path(sys.argv[4])

    body = body_path.read_bytes()
    if not body:
        raise ValueError("body image is empty")
    if (entry & (PAGE_SIZE - 1)) != ENTRY_OFFSET:
        raise ValueError("entry must be 64 bytes into a 4-KiB page")
    if entry < ENTRY_OFFSET or bss_end < entry:
        raise ValueError("invalid body address range")
    if bss_end - entry < len(body):
        raise ValueError("BSS end precedes end of file-backed body")
    if len(body) > 0xFFFFFFFF or bss_end > 0xFFFFFFFF:
        raise ValueError("ELF32 segment size/address overflow")

    image = bytearray(HEADER_BYTES)
    image.extend(body)

    load_vaddr = entry - (ENTRY_OFFSET - SEGMENT_OFFSET)
    p_filesz = len(image) - SEGMENT_OFFSET
    p_memsz = bss_end - load_vaddr
    if p_memsz < p_filesz:
        raise ValueError("PT_LOAD memory size is smaller than file size")
    if (load_vaddr - SEGMENT_OFFSET) & (PAGE_SIZE - 1):
        raise ValueError("PT_LOAD virtual/file offsets are not page-congruent")

    ident = b"\x7fELF" + bytes((1, 1, 1, 0)) + bytes(8)
    # e_phoff=32: the one PT_LOAD header overlaps section-table metadata.
    struct.pack_into(
        "<16sHHIIIIIHHHHHH",
        image,
        0,
        ident,
        2,                          # ET_EXEC
        3,                          # EM_386
        1,                          # EV_CURRENT
        entry,
        32,                         # e_phoff
        1,                          # overwritten by p_type
        SEGMENT_OFFSET,             # overwritten by p_offset
        load_vaddr & 0xFFFF,        # e_ehsize / low p_vaddr
        32,                         # e_phentsize / high p_vaddr
        1,                          # e_phnum / low p_paddr
        0,                          # e_shentsize / high p_paddr
        p_filesz & 0xFFFF,
        (p_filesz >> 16) & 0xFFFF,
    )
    struct.pack_into(
        "<IIIIIIII",
        image,
        32,
        1,                          # PT_LOAD
        SEGMENT_OFFSET,
        load_vaddr,
        1,                          # p_paddr (ignored by Linux)
        p_filesz,
        p_memsz,
        7,                          # PF_R | PF_W | PF_X
        PAGE_SIZE,                  # p_align
    )

    output_path.write_bytes(image)
    output_path.chmod(0o755)
    print(f"raw_elf32_bytes: {len(image)}")
    print(f"body_file_bytes: {len(body)}")
    print(f"entry: 0x{entry:08x}")
    print(f"load_vaddr: 0x{load_vaddr:08x}")
    print(f"segment_file_offset: {SEGMENT_OFFSET}")
    print(f"segment_file_bytes: {p_filesz}")
    print(f"segment_memory_bytes: {p_memsz}")
    print(f"sha256: {hashlib.sha256(image).hexdigest()}")


if __name__ == "__main__":
    main()
