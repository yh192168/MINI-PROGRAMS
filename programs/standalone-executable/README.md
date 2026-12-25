# Standalone Executable

Maintainer: YH192-Studio.

## Proposed record scope

**Working title:** Smallest self-contained native executable program with no user-space runtime dependencies.

The first contract is deliberately narrow and objectively testable: a single Linux x86-64 ELF executable writes the byte `Y` to standard output and exits successfully. The complete ELF file, including its executable headers, is counted. The executable must not use an interpreter, dynamic loader, shared library, or external runtime package. It may use the declared Linux x86-64 system-call ABI.

This is a self-contained *user-space executable*, not a bare-metal program and not an operating system. The Linux kernel remains an external platform service. The separate Minimal OS project tests the bare-metal boundary.

## First implementation

`tiny/linux_x86_64.asm` constructs the ELF header, one RX load segment, the syscall-only entry point, and the output byte directly in NASM flat-binary mode. No C compiler, C runtime, dynamic loader, linker, or post-link stripper is required.

The test verifies exact observable output, exit status, a single load segment, and absence of ELF interpreter/dynamic section. CI measures the complete raw file and records its SHA-256.

## Guinness status

This is a proposed record scope only. Guinness World Records has not approved the title, comparison class, or evidence rules. Before claiming a record, confirm whether the title competes with existing smallest executable / computer-program categories and whether system-call dependence is allowed.
