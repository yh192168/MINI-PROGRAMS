#!/usr/bin/env python3
"""Remove non-loadable section metadata from a static x86-64 ELF executable.

The Linux loader uses the ELF header and program headers, not section headers.
This post-link transform is restricted to static ET_EXEC files with no
PT_INTERP/PT_DYNAMIC segment. It preserves all file-backed load segments.
"""
from __future__ import annotations

import os
import struct
import sys
from pathlib import Path

ELF_HEADER = struct.Struct("<16sHHIQQQIHHHHHH")
PROGRAM_HEADER = struct.Struct("<IIQQQQQQ")
PT_LOAD = 1
PT_DYNAMIC = 2
PT_INTERP = 3
PT_GNU_STACK = 0x6474E551
EM_X86_64 = 62
ET_EXEC = 2


def strip_sections(path: Path) -> int:
    data = bytearray(path.read_bytes())
    if len(data) < ELF_HEADER.size:
        raise ValueError("file is shorter than an ELF64 header")

    header = ELF_HEADER.unpack_from(data)
    ident, elf_type, machine, version, entry, phoff, shoff, flags, ehsize, phentsize, phnum, shentsize, shnum, shstrndx = header
    if ident[:4] != b"\x7fELF" or ident[4] != 2 or ident[5] != 1 or ident[6] != 1:
        raise ValueError("expected a little-endian ELF64 file")
    if elf_type != ET_EXEC or machine != EM_X86_64 or version != 1:
        raise ValueError("expected an x86-64 ET_EXEC binary")
    if ehsize != ELF_HEADER.size or phentsize != PROGRAM_HEADER.size or phnum == 0:
        raise ValueError("unexpected ELF/program-header layout")

    ph_end = phoff + phentsize * phnum
    if phoff < ehsize or ph_end > len(data):
        raise ValueError("program-header table is outside the file")

    load_ranges: list[tuple[int, int]] = []
    last_load_byte = 0
    for index in range(phnum):
        p_type, p_flags, p_offset, p_vaddr, p_paddr, p_filesz, p_memsz, p_align = PROGRAM_HEADER.unpack_from(
            data, phoff + index * phentsize
        )
        if p_type in (PT_DYNAMIC, PT_INTERP):
            raise ValueError("dynamic/interpreter segments are not supported")
        if p_type == PT_LOAD:
            end = p_offset + p_filesz
            if end > len(data):
                raise ValueError("loadable segment extends beyond the file")
            load_ranges.append((p_offset, end))
            last_load_byte = max(last_load_byte, end)
        elif p_type != PT_GNU_STACK and p_filesz:
            raise ValueError(f"unsupported file-backed program segment type {p_type}")

    if not load_ranges or last_load_byte < ph_end:
        raise ValueError("no valid load segment contains the ELF/program headers")

    for index in range(phnum):
        p_type, _, p_offset, _, _, p_filesz, _, _ = PROGRAM_HEADER.unpack_from(
            data, phoff + index * phentsize
        )
        if p_type != PT_LOAD and p_filesz:
            end = p_offset + p_filesz
            if not any(start <= p_offset and end <= stop for start, stop in load_ranges):
                raise ValueError("non-load segment data would be discarded")

    if shoff and (shentsize == 0 or shoff + shentsize * shnum > len(data)):
        raise ValueError("section-header table is malformed")

    original_size = len(data)
    struct.pack_into("<Q", data, 40, 0)          # e_shoff
    struct.pack_into("<HHH", data, 58, 0, 0, 0)  # e_shentsize, e_shnum, e_shstrndx
    path.write_bytes(data[:last_load_byte])
    os.chmod(path, path.stat().st_mode | 0o111)
    return original_size - last_load_byte


if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit(f"usage: {sys.argv[0]} ELF_FILE")
    try:
        saved = strip_sections(Path(sys.argv[1]))
    except (OSError, ValueError, struct.error) as exc:
        raise SystemExit(f"elf-strip-sections: {exc}")
    print(f"removed non-loadable section metadata: {saved} bytes")
