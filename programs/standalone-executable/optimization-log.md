# Standalone executable optimization log

## BIOS boot-sector profiles

NASM 3.01 produced two bootable 512-byte sector images. The size includes the signature and padding, not just instructions.

| Profile | Code bytes | Complete image | SHA-256 | Result |
|---|---:|---:|---|---|
| Direct VGA text-memory write | 14 | 512 | `411a290aa089b7e8a5665cdcb36f65ee7bff92f9a040ff37dd2aa88fe9e0bad3` | Passed 16-bit execution test |
| BIOS INT 10h teletype | **9** | 512 | `ffcbe5ee47904ee9fa596dd7119faf9ce06352411cdb12db19369e28a33de004` | Passed INT 10h interface test |

The BIOS teletype payload is shorter by five bytes, but it calls BIOS video service INT 10h/AH=0Eh. The direct-VGA code initializes ES and writes the character/attribute word directly to physical VGA text memory, avoiding the video interrupt. Both require BIOS boot transfer and a preinitialized text display.

## Test evidence

GitHub Actions run [51865200964](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51865200964) passed both variants. The direct-VGA test executed the machine code and checked the VGA text cell. The BIOS alternative test checked the interrupt number and register contract and modeled the teletype output in the 16-bit emulator; it does not claim to emulate every vendor BIOS.

No record claim is made across other firmware or executable formats. The 512-byte result is for a single-sector PC-compatible BIOS boot image.
