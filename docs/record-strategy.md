# Guinness record strategy — MINI-PROGRAMS

**Owner / project identity:** YH192-Studio  
**End goal:** submit each MINI-PROGRAMS project as its own record proposal and seek official Guinness World Records recognition for each.

## Independent record attempts

Shogi, Othello, Chess, Pong, and future projects are separate candidates. They do not share one byte-count category. Each needs a distinct proposed title and a clearly stated definition of what the program must do.

| Project | Candidate title direction | Current status |
|---|---|---|
| Shogi | Smallest executable program that can play a defined standard-Shogi game contract | Engineering and prior-art research; not approved |
| Othello | Smallest executable program that plays Othello under a defined legal-play contract | Move-selector prototype only; not approved |
| Chess | Smallest executable program that plays Chess under a defined legal-play contract | Legal-move reference baseline; not approved |
| Pong | Smallest complete single-player computer game / Pong implementation under a defined interaction contract | POSIX terminal baseline; not approved |

The wording above is a research direction, not an official Guinness title. Guinness decides whether a title is suitable, how it is worded, what counts, and what evidence is required. No title or attempt is described as approved until written confirmation exists.

## Required work for every project

1. Survey existing records and prior art; distinguish record-holder results from hobby-project claims.
2. Define the smallest verifiable behavior that still satisfies the proposed game/program category.
3. Submit a title proposal and wait for Guinness's official definition and evidence requirements before treating the attempt as approved.
4. Freeze the executable scope, platform, input/output contract, runtime dependencies, and byte-counting rules.
5. Build the smallest candidate while keeping a separate readable reference and independent verifier.
6. Record exact toolchain versions, build commands, source revision, binary size, SHA-256, disassembly, and reproducible test evidence.
7. Prepare independent witnesses or other required evidence according to the official guidelines for that specific attempt.
8. Submit the evidence through the approved process and describe the record as official only after Guinness confirms certification.

## Development-environment minimization

The toolchain is part of the engineering problem. Prefer static HTML, plain C, NASM or similarly small assemblers, system calls, flat binaries, and short reproducible scripts. Avoid frameworks, runtime package managers, code generators, and build daemons unless measurements show they are necessary.

Verification dependencies may be larger than the candidate executable. Keep them in a clearly separated test environment and disclose them. Never remove a test merely to make a size claim look better.

## Evidence classes

- **Experimental:** a local candidate or an unverified measurement.
- **Reproduced:** CI or an independent verifier rebuilds the exact binary and passes the declared tests.
- **Submitted:** evidence has been sent under the applicable official process.
- **Approved / certified:** only the status explicitly granted by Guinness.

These terms must not be conflated.
