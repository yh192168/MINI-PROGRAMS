# Compact RLE File Compressor

**Verified candidate: 762 bytes** — stripped static freestanding Linux x86-64 ELF.

SHA-256: `18aeb050f9ec3302ea8799925e6f29e8c4c4c81bc59d9d771fe77df2012d6254`

The selected profile uses GCC `-Oz -flto -fno-inline-small-functions`. The complete ELF has one `PT_LOAD` segment, no section-header table, no C library, no dynamic loader, and no undefined external symbols.

## Behavior contract

- Payloads are limited to 127 uncompressed bytes.
- Input begins with two bytes: mode and payload length, followed by that many bytes.
- Mode 0 compresses raw data. Mode 1 decompresses an encoded stream.
- Output is one length byte followed by the result.
- The compressed stream starts with the original uncompressed length byte.
- Control 0–127 means a literal run of control+1 bytes. Control 128–255 means a repeated run of (control & 127)+1 copies of the next byte.
- The decoder requires the final output length to equal the original-length header exactly. Truncated, overlong, or inconsistent streams are rejected.
- The tiny protocol uses one read for the two-byte header, one read for the declared payload, and one write for the length-prefixed result. Partial reads/writes are not retried.

This is a constrained PackBits-style RLE demonstrator. **It is lossless but does not guarantee that data gets smaller**; incompressible inputs can expand. It is not a replacement for general-purpose ZIP, gzip, or zstd.

## Compiler comparison

All five compiler profiles passed the reference and independent protocol tests:

| Compiler profile | Bytes |
|---|---:|
| `-Os -flto` | 763 |
| `-Oz -flto` | **762** |
| `-Oz -flto -fno-inline-small-functions` | **762** |
| `-Oz -flto -fno-jump-tables` | **762** |
| `-Oz -flto -fno-inline-small-functions -fno-jump-tables` | **762** |

## Verification and build

- Reference tests cover empty data, all-repeated bytes, two-byte runs, literal-heavy data, 127-byte inputs, invalid parameters, truncated runs, output overruns, and trailing token rejection.
- The independent Python oracle passed **308 round trips** across fixed cases and 300 deterministic random byte strings, then checked malformed packets and oversized raw input.
- All five candidates passed the one-`PT_LOAD` and no-undefined-symbol checks.
- Compiler matrix passed in [GitHub Actions run #51899632046](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51899632046); integrated repository build/size workflow passed in [run #51899632153](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51899632153).

```sh
make -C programs file-compressor-build
make -C programs file-compressor-test
make -C programs size
```

This is a small RLE compressor, not a general archive format or a Guinness-certified record.
