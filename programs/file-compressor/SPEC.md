# Compact RLE file-compressor protocol

## Scope

The format is a PackBits-style byte-run encoding for payloads up to 127 bytes. It is lossless but may expand incompressible input; it is not intended to replace general-purpose ZIP, gzip, or zstd.

## Packet format

Input begins with two bytes: mode and payload length, followed by exactly that many bytes.

- Mode 0: compress raw data. Payload length must be 0–127.
- Mode 1: decompress an encoded stream. Payload length must be 1–129.
- Bytes after the declared payload are ignored.

The compressor's output is a one-byte compressed-payload length followed by the compressed payload. The compressed payload starts with the original length byte (0–127).

Token encoding:
- Control 0–127: literal run of control+1 bytes, immediately followed by those bytes.
- Control 128–255: repeated run of (control & 127)+1 copies of the next byte.

The decompressor requires the expanded output length to match the leading original-length byte exactly. Truncated runs, over-expansion, under-expansion, and extra token bytes are invalid.

## Tiny executable

The Linux x86-64 freestanding ELF reads the 2-byte packet header and then the declared payload using one blocking read per part. It emits the length-prefixed result using one blocking write. Partial reads/writes are not retried. The maximum input packet is 131 bytes and maximum output is 130 bytes.
