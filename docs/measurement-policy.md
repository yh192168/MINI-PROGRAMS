# Measurement policy for MINI-PROGRAMS

## Primary metric

The primary metric is the byte length of the uncompressed, runnable executable file that satisfies the declared behavior contract on the declared platform. Count the exact file distributed to a verifier. Do not substitute source length, archive size, package size, compressed size, or memory consumption.

## Required report fields

1. Project and profile name.
2. Exact behavior contract, rules implemented, and exclusions.
3. Input/output protocol and example session.
4. CPU architecture, operating system, ABI, executable format, and loader.
5. External runtime/library dependencies and platform services.
6. Compiler/assembler/linker name and version, with every build flag.
7. Raw executable bytes before and after stripping, where relevant.
8. SHA-256 of the measured executable.
9. Runtime memory, reported separately.
10. Exact test command and independent correctness results.

## Scope profiles

- Rules kernel: validates or applies a move/state transition, but may not provide a user interface.
- Complete playable game: accepts user input and supports all rules in the declared game variant.
- Computer opponent: accepts a position and returns a legal move. Strength is separate from legality.
- Computer game: interactive loop, input, rendering/output, state updates, collision/rules, and terminal conditions. A physics kernel alone is not a complete game.

Do not compare unlike profiles without labeling them. If an operating system supplies rendering, random numbers, or input, document that dependency. Runtime services are not silently treated as free.

## Assembly and direct machine-code generation

Assembly, linker scripts, custom binary formats, and hand-written machine-code bytes are allowed. A hand-authored binary must be reproducible from a source representation or documented byte-generation script, with disassembly and the same tests as the readable reference build.

## Verification

Every optimization must pass the same test contract as its reference implementation. Prefer differential tests against a separately written oracle, deterministic random seeds, and edge-case fixtures. Keep reference source readable.

## Record status

A project-published size, a locally reproduced build, and an official Guinness World Records result are different evidence classes. Do not call an experiment an official record until a title and evidence rules have been accepted.
