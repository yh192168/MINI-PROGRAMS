# Fixed-phrase typing test protocol

## Challenge

The program always prompts the user to type the exact ASCII phrase:

`SMALL CODE BUILDS FAST`

The comparison is case-sensitive and compares each entered byte with the target at the same character index. Missing characters and incorrect positions do not count as correct. Extra characters beyond the target do not increase the score; inputs longer than the 64-byte buffer are scored as zero.

## Interaction

- Write the prompt `Type: SMALL CODE BUILDS FAST\n`.
- Read keyboard input until LF or CR. The terminal's normal line discipline provides local echo and editing.
- Use Linux `CLOCK_MONOTONIC` timestamps immediately before the first input byte and after the line terminator.
- Print correct positions out of 22, integer accuracy percentage, elapsed milliseconds, and integer WPM.
- WPM is `correct_characters * 12000 / elapsed_milliseconds`, equivalent to five-character words per minute.
- EOF or a syscall failure before the line terminator exits non-zero.

The compact profile uses only Linux x86-64 `read`, `write`, `clock_gettime`, and `exit` syscalls. It is a small fixed-phrase typing test rather than a general typing tutor or arbitrary phrase engine.
