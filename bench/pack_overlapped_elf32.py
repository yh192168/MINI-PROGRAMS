#!/usr/bin/env python3
"""Pack a Linux/i386-only ELF image with overlapping ELF and program headers.

This intentionally non-canonical file places its sole PT_LOAD program header
at file offset 32, overlapping the ELF section-table metadata fields. Linux's
ELF loader reads e_phoff/e_phentsize/e_phnum and the program header, but does
not need section headers to execute the image. Do not treat this as a portable
or generally well-formed ELF file.
"""
from __future__ import annotations

import hashlib
import pathlib
import struct
import sys


ELF_BASE = 0x00200000
PHDR_VADDR = ELF_BASE + 52
HEADER_SIZE = 64


def main() -> None:
    if len(sys.argv) != 5:
        raise SystemExit(
            "usage: pack_overlapped_elf32.py RAW ENTRY BSS_END OUTPUT"
        )

    raw_path = pathlib.Path(sys.argv[1])
    entry = int(sys.argv[2], 0)
    bss_end = int(sys.argv[3], 0)
    out_path = pathlib.Path(sys.argv[4])

    image = bytearray(raw_path.read_bytes())
    if len(image) < HEADER_SIZE:
        raise SystemExit("raw image is shorter than the 64-byte header area")
    if entry < ELF_BASE + HEADER_SIZE or entry >= ELF_BASE + len(image):
        raise SystemExit(f"entry point outside file-backed image: 0x{entry:x}")
    if bss_end < ELF_BASE + len(image):
        raise SystemExit(
            f"BSS end precedes file image: 0x{bss_end:x}, "
            f"file end 0x{ELF_BASE + len(image):x}"
        )

    p_filesz = len(image) - 52
    p_memsz = bss_end - PHDR_VADDR
    if p_filesz <= 0 or p_memsz < p_filesz:
        raise SystemExit(
            f"invalid segment sizes: filesz={p_filesz}, memsz={p_memsz}"
        )
    for name, value in (("entry", entry), ("filesz", p_filesz),
                        ("memsz", p_memsz)):
        if not 0 <= value <= 0xFFFFFFFF:
            raise SystemExit(f"{name} does not fit ELF32: {value}")

    ident = b"\x7fELF" + bytes((1, 1, 1, 0)) + bytes(8)
    # The section-table fields are intentionally overwritten by the PT_LOAD
    # header below. e_shoff=1 and e_shentsize=0 make no usable section table.
    struct.pack_into(
        "<16sHHIIIIIHHHHHH",
        image,
        0,
        ident,
        2,              # ET_EXEC
        3,              # EM_386
        1,              # EV_CURRENT
        entry,
        32,             # e_phoff: deliberately overlaps ELF header metadata
        1,              # overwritten by p_type
        52,             # overwritten by p_offset
        52,             # e_ehsize, also low half of p_vaddr
        32,             # e_phentsize, also high half of p_vaddr
        1,              # e_phnum, also low half of p_paddr
        0,              # e_shentsize, also high half of p_paddr
        p_filesz & 0xFFFF,
        (p_filesz >> 16) & 0xFFFF,
    )
    struct.pack_into(
        "<IIIIIIII",
        image,
        32,
        1,              # PT_LOAD
        52,             # p_offset
        PHDR_VADDR,     # p_vaddr
        1,              # p_paddr (ignored by Linux)
        p_filesz,
        p_memsz,
        7,              # PF_R | PF_W | PF_X
        1,              # p_align: page-offsets still match
    )

    out_path.write_bytes(image)
    out_path.chmod(0o755)
    digest = hashlib.sha256(image).hexdigest()
    print(f"overlapped_elf32_bytes: {len(image)}")
    print(f"entry: 0x{entry:08x}")
    print(f"bss_end: 0x{bss_end:08x}")
    print(f"p_filesz: {p_filesz}")
    print(f"p_memsz: {p_memsz}")
    print(f"sha256: {digest}")


if __name__ == "__main__":
    main()
