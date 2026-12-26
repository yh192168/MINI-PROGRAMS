# Tiny Codecs v0.1

- Unsigned integers use little-endian base-128 varints (LEB128).
- Each byte stores seven payload bits; the high bit indicates continuation.
- Signed integers use ZigZag mapping: non-negative values map to even codes, negative values to odd codes.
- Decoders reject truncated inputs and encodings longer than the supported 64-bit range.
