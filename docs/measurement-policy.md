# Measurement and development policy — MINI-PROGRAMS

## Final objective
YH192-Studio intends to submit every MINI-PROGRAMS entry as a separate Guinness World Records proposal and seek official recognition for each. Every project must maintain its own record definition and evidence path. No project may describe a proposed title or local size result as an approved or certified record.

## Primary metric
The primary metric is the byte length of the exact runnable executable that satisfies the declared behavior contract on the declared platform. Count the exact file distributed to a verifier. Do not substitute source length, archive size, package size, compressed size, or memory consumption.

## Required report fields
1. Project and profile name.
2. Exact behavior contract, implemented rules, and exclusions.
3. Input/output protocol and example session.
4. CPU architecture, operating system, ABI, executable format, and loader.
5. External runtime/library dependencies and platform services.
6. Compiler/assembler/linker name and version, with every build flag.
7. Raw executable bytes before and after stripping, where relevant.
8. SHA-256 of the measured executable.
9. Runtime memory, reported separately.
10. Exact test command and independent correctness results.
11. Development/build environment dependencies and reproducible setup.
12. Record-title proposal status and official instructions received.

## Scope profiles
- Rules kernel: validates or applies a move/state transition, but may not provide a user interface.
- Complete playable game: accepts user input and supports all rules in the declared game variant.
- Computer opponent: accepts a position and returns a legal move. Strength is separate from legality.
- Computer game: interactive loop, input, rendering/output, state updates, collision/rules, and terminal conditions.

Do not compare unlike profiles without labeling them. If an operating system supplies rendering, random numbers, input, or loading, document that dependency. Runtime services are not silently treated as free.

## Minimize the development environment
- Prefer static HTML/CSS and plain source files over frontend frameworks and build systems.
- Prefer compiler/assembler tools already available on the target development platform.
- Avoid package managers, dependency trees, code generators, and build daemons unless they materially improve correctness or reproducibility.
- Use concise Makefiles and simple shell scripts.
- Separate test-only dependencies (Python, emulators, sanitizers) from runtime dependencies of the candidate executable.
- Do not remove independent tests merely to reduce the reported byte count.

## Assembly and machine-code generation
Assembly, linker scripts, custom binary formats, and hand-written machine-code bytes are allowed. A hand-authored binary must be reproducible from source or a documented byte-generation script, with disassembly and the same tests as the readable reference build.

## Verification and record status
Every optimization must pass the same test contract as its reference implementation. Prefer differential tests against a separately written oracle, deterministic random seeds, and edge-case fixtures.

A project-published size, a locally reproduced build, a submitted Guinness attempt, an approved title, and an officially certified result are different evidence classes.
