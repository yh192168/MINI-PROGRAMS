#!/usr/bin/env python3
"""Wrap an already-linked i386 body as a non-compressed overlapped ELF32.

The body remains linked at its final execution address. Its bytes begin at
file offset 64; the single PT_LOAD maps that exact range to body_base.
"""
from __future__ import annotations

import hashlib
import pathlib
import struct
import sys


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
    header_bytes = 64
    file_offset = header_bytes
    load_vaddr = entry
    if (entry & 0xFFF) != header_bytes:
        raise ValueError("entry must be 64 bytes into a page to match ELF file offset")
    if not body:
        raise ValueError("body image is empty")
    if entry < header_bytes or bss_end < entry:
        raise ValueError("invalid body address range")
    if bss_end - entry < len(body):
        raise ValueError("BSS end precedes end of file-backed body")
    if len(body) > 0xFFFFFFFF or bss_end > 0xFFFFFFFF:
        raise ValueError("ELF32 segment size/address overflow")

    image = bytearray(header_bytes)
    image.extend(body)

    ident = b"\x7fELF" + bytes((1, 1, 1, 0)) + bytes(8)
    # e_phoff=32: the sole program header intentionally overlaps section
    # header fields. The Linux ELF loader uses PT_LOAD, not section headers.
    struct.pack_into(
        "<16sHHIIIIIHHHHHH",
        image,
        0,
        ident,
        2,          # ET_EXEC
        3,          # EM_386
        1,          # EV_CURRENT
        entry,
        32,         # e_phoff
        1,          # overwritten by p_type
        file_offset, # overwritten by p_offset
        load_vaddr & 0xFFFF, # e_ehsize / low p_vaddr
        32,         # e_phentsize / high p_vaddr
        1,          # e_phnum / low p_paddr
        0,          # e_shentsize / high p_paddr
        len(body) & 0xFFFF,
        (len(body) >> 16) & 0xFFFF,
    )
    struct.pack_into(
        "<IIIIIIII",
        image,
        32,
        1,                  # PT_LOAD
        file_offset,
        load_vaddr,
        1,                  # p_paddr (ignored by Linux)
        len(body),
        bss_end - load_vaddr,
        7,                  # PF_R | PF_W | PF_X
        1,                  # p_align
    )

    output_path.write_bytes(image)
    output_path.chmod(0o755)
    print(f"raw_elf32_bytes: {len(image)}")
    print(f"body_file_bytes: {len(body)}")
    print(f"entry: 0x{entry:08x}")
    print(f"load_vaddr: 0x{load_vaddr:08x}")
    print(f"segment_file_offset: {file_offset}")
    print(f"bss_end: 0x{bss_end:08x}")
    print(f"sha256: {hashlib.sha256(image).hexdigest()}")


if __name__ == "__main__":
    main()
