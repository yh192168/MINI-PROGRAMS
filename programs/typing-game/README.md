# Fixed-Phrase Typing Test

**Initial implementation:** a terminal typing-speed test for the fixed phrase `SMALL CODE BUILDS FAST`.

The program measures elapsed monotonic time, the number of matching character positions, accuracy, and words per minute. It accepts terminal line editing through the normal canonical TTY mode and is also testable through standard input.

The tiny executable uses direct Linux x86-64 syscalls and has no C-library dependency. Its behavior contract is specified in [SPEC.md](SPEC.md).

## Build and test

```sh
make -C programs typing-build
make -C programs typing-test
```

The first byte count and hash will be recorded after the compiler-size matrix and integrated CI pass. This is an engineering candidate, not a Guinness-certified record.
