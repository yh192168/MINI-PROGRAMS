# Fixed-Phrase Typing Test

**Smallest verified candidate: 830 bytes** — stripped static freestanding Linux x86-64 ELF.

SHA-256: `f133ea0b43f5a8e66130448a65056e829f02b8ee27a997dbc3c0f46a807d2beb`

The selected `typing-game-linux-x86_64` profile uses GCC `-Oz -flto -fno-inline-small-functions`. It writes the prompt once, takes one blocking read of up to 64 input bytes, and writes the result once. The line must arrive in that read (normal canonical TTY input returns the completed line when Enter is pressed); partial reads/writes are not retried.

A **878-byte streaming alternative** (`typing-game-stream-linux-x86_64`, SHA-256 `dcfee7ce87c8c72ae31bee687a4ae0ad5264b5412428c7e979aa3ce2044e31d5`) reads one character at a time until LF/CR and retries partial writes. Use that profile when partial input delivery must be tolerated.

Both are statically linked, one-`PT_LOAD` ELF64 executables using only `read`, `write`, `clock_gettime`, and `exit` syscalls. Neither has a C-library, dynamic-loader, or undefined-symbol dependency.

## Behavior contract

The program always prompts the user to type:

`SMALL CODE BUILDS FAST`

Comparison is case-sensitive and position-by-position. Missing or incorrect positions do not count; extra characters after the 22-character target do not increase the score. The result reports correct positions out of 22, integer accuracy percentage, elapsed milliseconds, and integer words per minute.

Timing uses `CLOCK_MONOTONIC`; WPM is `correct_characters * 12000 / elapsed_milliseconds`, the standard five-character word conversion. The normal terminal line discipline provides local echo and editing. The tiny profile is a fixed-phrase terminal typing test, not a general typing tutor.

## Compiler comparison

All five compiler profiles were tested against the same reference and protocol tests:

| Compiler profile | Single-I/O candidate | Streaming candidate |
|---|---:|---:|
| `-Os -flto` | 878 B | 926 B |
| `-Oz -flto` | **830 B** | 878 B |
| `-Oz -flto -fno-inline-small-functions` | **830 B** | **878 B** |
| `-Oz -flto -fno-jump-tables` | **830 B** | 878 B |
| `-Oz -flto -fno-inline-small-functions -fno-jump-tables` | **830 B** | 878 B |

The selected single-I/O candidate is 48 bytes smaller than the streaming profile under the same GCC size optimization.

## Verification and build

- Reference score tests cover exact typing, lower-case mismatch, truncated text, excess characters, zero elapsed-time handling, and percentage/WPM arithmetic.
- The independent terminal protocol tests passed 4 score cases plus EOF rejection for every compiler variant.
- All candidates passed the one-`PT_LOAD` and no-undefined-symbol checks.
- The 5-profile matrix passed in [GitHub Actions run #51896759206](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51896759206); the integrated repository build/size workflow passed in [run #51896759177](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51896759177).

```sh
make -C programs typing-build     # 830 B single-I/O and 878 B streaming
make -C programs typing-test
make -C programs size
```

These are reproducible engineering candidates, not Guinness-certified records.
