# Compact RLE File Compressor

Initial implementation: a lossless PackBits-style RLE compressor/decompressor for payloads up to 127 bytes.

Mode 0 compresses raw bytes; mode 1 expands the compressed form. The compressed stream stores the original length and then literal or repeated-byte runs. Every decompressed output must match the declared length exactly. Incompressible data may grow, so this is a constrained RLE demonstrator rather than a general-purpose archive format.

The tiny Linux x86-64 executable uses direct syscalls and a two-part, length-prefixed input protocol. The format and limits are documented in [SPEC.md](SPEC.md).

```sh
make -C programs file-compressor-build
make -C programs file-compressor-test
```

The first byte count and SHA-256 will be recorded after compiler-matrix and integrated CI verification. This is an engineering candidate, not a Guinness-certified record.
