# RLE Compressor v0.1

- Input is an arbitrary byte sequence.
- Encoding is a sequence of two-byte records: unsigned run length (1–255), then repeated byte value.
- Runs longer than 255 are split into multiple records.
- The decoder rejects zero-length runs, truncated records, and output-buffer overflow.
- Compression ratio is data-dependent; random or already-compressed data may expand.
- The reported algorithm is a lossless RLE profile, not a claim of superiority over DEFLATE/Zstandard/LZ-family formats.
