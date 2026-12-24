#!/usr/bin/env python3
"""Pack a compressed game image into a Linux/i386 self-unpacking ELF32 file.

The sole PT_LOAD header intentionally overlaps normal section-table fields.
This is non-canonical ELF and is supported only as a measured Linux loader
experiment. The compressed payload is appended after the small unpacker stub.
"""
from __future__ import annotations

import hashlib
import pathlib
import struct
import sys

OUTER_BASE = 0x00200000
LOAD_VADDR = OUTER_BASE + 52
ENTRY = OUTER_BASE + 64
BODY_BASE = 0x00204000
HEADER_PAD = 64


def read_u32(image: bytearray, offset: int) -> int:
    if offset < 0 or offset + 4 > len(image):
        raise ValueError(f"patch offset outside stub: {offset}")
    return struct.unpack_from("<I", image, offset)[0]


def write_u32(image: bytearray, offset: int, value: int) -> None:
    if offset < 0 or offset + 4 > len(image):
        raise ValueError(f"patch offset outside stub: {offset}")
    if not 0 <= value <= 0xFFFFFFFF:
        raise ValueError(f"32-bit patch value out of range: {value}")
    struct.pack_into("<I", image, offset, value)


def main() -> None:
    if len(sys.argv) != 9:
        raise SystemExit(
            "usage: pack_lzss_elf32.py STUB_RAW COMPRESSED BODY_RAW "
            "BODY_BSS_END PAYLOAD_RETURN DELTA_PATCH OUTPUT_END_PATCH OUTPUT"
        )

    stub_path = pathlib.Path(sys.argv[1])
    compressed_path = pathlib.Path(sys.argv[2])
    body_path = pathlib.Path(sys.argv[3])
    body_bss_end = int(sys.argv[4], 0)
    payload_return = int(sys.argv[5], 0)
    delta_patch = int(sys.argv[6], 0)
    output_end_patch = int(sys.argv[7], 0)
    output_path = pathlib.Path(sys.argv[8])

    image = bytearray(stub_path.read_bytes())
    compressed = compressed_path.read_bytes()
    body = body_path.read_bytes()

    if len(image) < HEADER_PAD:
        raise ValueError("stub image is shorter than its 64-byte header pad")
    if not compressed:
        raise ValueError("compressed payload is empty")
    if not body:
        raise ValueError("uncompressed body is empty")
    if BODY_BASE + len(body) >= body_bss_end:
        raise ValueError("BSS end must be after the file-backed body")
    if len(image) < HEADER_PAD:
        raise ValueError("missing outer ELF header pad")

    delta_patch_offset = delta_patch - OUTER_BASE
    payload_file_offset = len(image)

    # A zero __payload_return selects a direct absolute mov-immediate patch.
    # Otherwise, retain the original call/pop-relative address calculation.
    # ELF maps file offset n to OUTER_BASE+n with this PT_LOAD geometry.
    if payload_return == 0:
        payload_address = OUTER_BASE + payload_file_offset
    else:
        return_offset = payload_return - OUTER_BASE
        payload_address = payload_file_offset - return_offset
    write_u32(image, delta_patch_offset, payload_address)

    # A zero output-end symbol means that the decoder uses an in-band EOS token.
    if output_end_patch != 0:
        output_patch_offset = output_end_patch - OUTER_BASE
        write_u32(image, output_patch_offset, BODY_BASE + len(body))
    image.extend(compressed)

    p_filesz = len(image) - 52
    p_memsz = body_bss_end - LOAD_VADDR
    if p_filesz <= 0 or p_memsz < p_filesz:
        raise ValueError(
            f"invalid PT_LOAD sizes: filesz={p_filesz}, memsz={p_memsz}"
        )
    if body_bss_end > 0xFFFFFFFF or p_filesz > 0xFFFFFFFF:
        raise ValueError("ELF32 segment size/address overflow")
    if BODY_BASE < LOAD_VADDR + p_filesz:
        raise ValueError("decompression target overlaps compressed input")

    ident = b"\x7fELF" + bytes((1, 1, 1, 0)) + bytes(8)
    # The program header at offset 32 deliberately overwrites section-table
    # fields. The image has no usable section-header table.
    struct.pack_into(
        "<16sHHIIIIIHHHHHH",
        image,
        0,
        ident,
        2,                  # ET_EXEC
        3,                  # EM_386
        1,                  # EV_CURRENT
        ENTRY,
        32,                 # e_phoff
        1,                  # overwritten by p_type
        52,                 # overwritten by p_offset
        52,                 # e_ehsize / low p_vaddr
        32,                 # e_phentsize / high p_vaddr
        1,                  # e_phnum / low p_paddr
        0,                  # e_shentsize / high p_paddr
        p_filesz & 0xFFFF,
        (p_filesz >> 16) & 0xFFFF,
    )
    struct.pack_into(
        "<IIIIIIII",
        image,
        32,
        1,                  # PT_LOAD
        52,                 # p_offset
        LOAD_VADDR,         # p_vaddr
        1,                  # p_paddr (ignored by Linux)
        p_filesz,
        p_memsz,
        7,                  # PF_R | PF_W | PF_X
        1,                  # p_align
    )

    if image[:4] != b"\x7fELF":
        raise ValueError("packed image does not have an ELF magic header")
    if image[4:7] != bytes((1, 1, 1)):
        raise ValueError("packed image must be ELF32, little-endian, version 1")
    output_path.write_bytes(image)
    output_path.chmod(0o755)
    digest = hashlib.sha256(image).hexdigest()
    print(f"lzss_elf32_bytes: {len(image)}")
    print(f"stub_bytes: {payload_file_offset}")
    print(f"compressed_payload_bytes: {len(compressed)}")
    print(f"uncompressed_body_bytes: {len(body)}")
    print(f"body_bss_end: 0x{body_bss_end:08x}")
    print(f"sha256: {digest}")


if __name__ == "__main__":
    main()
