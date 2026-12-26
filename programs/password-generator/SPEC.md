# Password generator protocol

## Output contract

- Input: one byte containing the requested password length, 1–255.
- Output: exactly that many ASCII characters from `A-Z`, `a-z`, and `0-9`.
- Zero length is invalid (exit status 2, no output).
- Short input or a randomness/output error exits non-zero without writing a password.
- Additional input bytes after the first length byte are ignored.

## Randomness and selection

The Linux x86-64 executable obtains random bytes directly from the kernel `getrandom` system call. It uses rejection sampling: byte values 0–247 are accepted and mapped modulo 62; values 248–255 are discarded. Since 248 is divisible by 62, every character in the 62-character alphabet has equal probability. The program does not use timestamps, process IDs, or a non-cryptographic PRNG for password material.

The measured tiny ELF uses direct `read`, `getrandom`, `write`, and `exit` syscalls, with no C library or dynamic loader. The C reference accepts an injectable random-byte callback so tests can verify mapping and error handling deterministically.
