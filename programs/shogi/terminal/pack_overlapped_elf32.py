#!/usr/bin/env python3
"""Pack a Linux/i386 ELF image with overlapping ELF and program headers.

The sole PT_LOAD header is placed at file offset 32, overlapping ELF section
metadata fields that Linux does not need when the file has no section table.
This is intentionally non-canonical and Linux/i386-loader-specific. It is
not a portable ELF construction and must be measured as a separate profile.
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
        raise SystemExit("raw image is shorter than the 64-byte header region")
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
    struct.pack_into(
        "<16sHHIIIIIHHHHHH",
        image,
        0,
        ident,
        2,              # ET_EXEC
        3,              # EM_386
        1,              # EV_CURRENT
        entry,
        32,             # e_phoff: overlaps unused section metadata
        1,              # e_shoff is intentionally nonzero/ignored
        52,             # e_flags is a value ignored by Linux i386
        52,             # e_ehsize, preserved by p_vaddr low half
        32,             # e_phentsize, preserved by p_vaddr high half
        1,              # e_phnum, preserved by p_paddr low half
        0,              # e_shentsize, preserved by p_paddr high half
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
        1,              # p_paddr (ignored)
        p_filesz,
        p_memsz,
        7,              # PF_R | PF_W | PF_X
        1,              # p_align; file and virtual page offsets match
    )

    out_path.write_bytes(image)
    out_path.chmod(0o755)
    print(f"overlapped_elf32_bytes: {len(image)}")
    print(f"entry: 0x{entry:08x}")
    print(f"bss_end: 0x{bss_end:08x}")
    print(f"p_filesz: {p_filesz}")
    print(f"p_memsz: {p_memsz}")
    print(f"sha256: {hashlib.sha256(image).hexdigest()}")


if __name__ == "__main__":
    main()
