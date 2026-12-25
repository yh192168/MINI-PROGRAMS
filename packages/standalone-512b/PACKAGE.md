# Standalone executable — 512-byte BIOS boot-sector package

**Complete image size:** 512 bytes for both variants.  
**Target:** PC-compatible BIOS, Intel 8086-compatible real mode, VGA text mode.  
**Boot load address:** physical 7C00h.  
**Format:** single 512-byte BIOS boot sector including the 55 AA signature and padding.

## Included variants

| File | Complete image | Instruction payload | SHA-256 |
|---|---:|---:|---|
| `bin/standalone-direct-vga-512b.img` | 512 B | 14 B | `411a290aa089b7e8a5665cdcb36f65ee7bff92f9a040ff37dd2aa88fe9e0bad3` |
| `bin/standalone-bios-tty-512b.img` | 512 B | 9 B | `ffcbe5ee47904ee9fa596dd7119faf9ce06352411cdb12db19369e28a33de004` |

The direct-VGA variant initializes ES and writes the character/attribute word directly to VGA text memory at B800:0000, then loops. It does not call a BIOS video interrupt. The BIOS teletype variant calls INT 10h/AH=0Eh and depends on the BIOS video service and the active page-zero cursor.

The 9-byte instruction payload does not make the complete boot sector smaller: both complete images are 512 bytes. The two variants have different firmware assumptions and must be evaluated as separate profiles.

## Files

- `bin/`: both complete boot-sector images.
- `src/`: NASM source files.
- `tests/`: structural checks and 16-bit emulator tests.
- `docs/`: project overview and optimization log.
- `manifest.json`: executable hashes and dependencies.

## Rebuild and test

Requires NASM and Python 3 with `unicorn` installed.

```sh
./build.sh
```

The BIOS teletype test checks the INT 10h register contract and models the output effect in Unicorn; it is not a claim that every vendor BIOS is emulated.
