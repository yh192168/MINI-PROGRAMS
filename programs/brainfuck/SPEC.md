# Brainfuck v0.1

- Implements the eight standard commands: `><+-.,[]`.
- Tape: caller-supplied zeroed byte array; pointer movement outside it fails.
- Cells wrap modulo 256.
- Input exhaustion returns an error.
- Brackets are validated and paired before execution.
- An instruction budget prevents infinite loops in the verifier.
- Whitespace and other bytes are ignored.
