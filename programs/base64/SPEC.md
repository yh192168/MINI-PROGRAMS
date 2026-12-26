# Base64 v0.1

- Standard alphabet A–Z, a–z, 0–9, +, /.
- Output uses '=' padding to a multiple of four.
- Decoder accepts padded canonical input only and rejects invalid characters, misplaced padding, and insufficient output capacity.
- Whitespace is not ignored in v0.1.
