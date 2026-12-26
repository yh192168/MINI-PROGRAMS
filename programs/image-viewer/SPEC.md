# Image Viewer v0.1

- Input format: binary Netpbm PPM P6 only.
- Maximum dimensions: 320×200.
- Maximum channel value: exactly 255.
- Output: ANSI 24-bit terminal background colours, two character cells per source pixel.
- No PNG/JPEG decoding, colour profiles, alpha channel, scaling, or image libraries.
- The parser is tested independently from the terminal renderer.
