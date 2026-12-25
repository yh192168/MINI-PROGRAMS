# Standalone executable — draft specification

## Working title
Smallest self-contained native executable program with no user-space runtime dependencies.

## Required behavior
- Execute directly on the declared platform.
- Write exactly one byte, `Y`, to standard output.
- Exit with status 0.

## Execution contract
- Target CPU: x86-64.
- OS / ABI: Linux x86-64 system-call ABI.
- Format: ELF64 ET_EXEC.
- The delivered file must contain all program code and data.
- No script interpreter, ELF interpreter, dynamic loader, shared library, or separately installed user-space runtime.
- Linux kernel system calls are permitted and must be disclosed.
- This is not a bare-metal or OS-free execution claim.

## Measurement
Count every byte in the delivered executable, including ELF and program headers, code, and embedded output data. Report file size, SHA-256, NASM version, source, and verification transcript.

## Verification
Run the executable in a clean Linux x86-64 environment. Verify exact stdout `Y`, empty stderr, exit status 0, no PT_INTERP, no PT_DYNAMIC, exactly one RX PT_LOAD segment, and no runtime library dependencies.

## Guinness submission
The title and rules are provisional. Obtain written Guinness title/guideline approval before treating the result as an official attempt.
