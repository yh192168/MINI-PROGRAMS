# Smallest standalone executable — BIOS boot-sector profile

## Candidate definition

This project measures a complete bootable image that performs one visible task without a host operating system, interpreter, dynamic loader, or language runtime.

The initial profile targets an IBM PC-compatible machine booting a 16-bit x86 BIOS boot sector. The program writes one bright-yellow exclamation mark to the upper-left VGA text cell, then enters a permanent short-jump loop.

## Execution contract

- CPU: Intel 8086-compatible 16-bit real mode.
- Load address: physical address 0x7C00, the conventional BIOS boot-sector address.
- Image format: exactly one 512-byte boot sector.
- Signature: bytes 55 AA at offsets 510–511.
- Output: character byte 0x21 and attribute byte 0x0E at VGA text memory 0xB8000.
- Firmware assumption: the BIOS has initialized VGA text mode before transferring control.
- Program does not call BIOS interrupts, DOS, an operating system, a C runtime, a dynamic loader, or external libraries.
- After writing the cell, it remains in a short jump loop.

The BIOS is the boot loader and establishes the initial machine environment. VGA text memory is the hardware output interface. These platform assumptions are part of the contract and are not hidden.

## Measurement

The record-facing size is the complete 512-byte boot image, not the source file and not just the instruction bytes. The boot-sector format reserves 2 bytes for the signature and the remaining unused sector bytes are zero padding. The machine-code payload is reported separately to make the format overhead explicit.

## Verification

The build target assembles the flat binary using NASM. The test target checks the 512-byte image length, boot signature, exact instruction bytes, zero padding, and actual execution in a 16-bit x86 emulator. The emulator starts the program at 0000:7C00 with hostile register values and direction flag set, then verifies that the VGA cell contains 21 0E.

The emulator and Python test harness are verification dependencies only. They are not part of the boot image.

## Verified candidates

Both images are complete 512-byte boot sectors assembled with NASM 3.01. The 512-byte size includes the BIOS-required 55 AA signature and unused padding.

| Profile | Full image | Code payload | SHA-256 | Verification |
|---|---:|---:|---|---|
| Direct VGA | **512 B** | 14 B | `411a290aa089b7e8a5665cdcb36f65ee7bff92f9a040ff37dd2aa88fe9e0bad3` | Executed in 16-bit emulator; VGA memory store verified |
| BIOS teletype | **512 B** | **9 B** | `ffcbe5ee47904ee9fa596dd7119faf9ce06352411cdb12db19369e28a33de004` | INT 10h register contract and modeled output verified |

GitHub Actions run [51865200964](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51865200964) passed both build and test profiles. The direct-VGA variant is the primary candidate because it writes to the VGA memory-mapped text buffer without calling the BIOS video interrupt. The BIOS teletype variant has a smaller instruction payload but relies on the BIOS video service and the preinitialized page-zero cursor. Both remain 512-byte images, so the smaller BIOS instruction payload does not reduce the complete boot image size.

## Status

Engineering candidates verified in CI; no Guinness title has been approved and no record has been certified. The 512-byte image size is specific to the chosen single-sector BIOS boot format; it is not a claim that 512 bytes is the smallest possible independent executable across all architectures, firmware interfaces, or image formats.


## Second profile: BIOS teletype

The alternative `boot_bios_tty.asm` uses BIOS video interrupt 10h, function AH=0Eh, after clearing BH to select page zero. Its instruction payload is 9 bytes, compared with 14 bytes for the direct-VGA profile. Both images are exactly 512 bytes because the BIOS boot-sector format requires a complete 512-byte sector with the 55 AA signature.

This is a separate execution contract: it depends on the BIOS teletype service and an initialized text mode/current cursor. The 14-byte direct-VGA profile avoids that video interrupt and writes the VGA text cell directly; its output location is fixed. The 9-byte code payload is therefore not automatically the more independent candidate. Both profiles are tested separately, and the full 512-byte sector is the measured executable.

The BIOS profile's Unicorn test checks the INT 10h function number and register arguments and models the documented teletype write to the active cursor. It verifies the caller's BIOS interface, not a specific vendor BIOS implementation. The direct-VGA test executes the actual store instruction in the emulator.
