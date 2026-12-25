# Guinness record strategy — MINI-PROGRAMS

**Maintainer:** YH192-Studio  
**End goal:** submit each project as a separate Guinness World Records proposal and seek official recognition.

## One project, one record proposal

Shogi, Othello, Chess, Pong, the first-person maze, the standalone executable, and future candidates are separate attempts. They do not share one byte-count category. Each requires a precise title proposal, function contract, prior-art comparison, execution environment, measurement method, independent verifier, and evidence plan.

| Project | Candidate title direction | Current status |
|---|---|---|
| Shogi | Smallest executable program that plays a specifically defined standard-Shogi game | 100 B experimental goal; verified DOS COM move-generator is 145 B, not a playable engine; title not approved |
| Othello | Smallest executable program that plays Othello under a specified legal-play contract | 1,000 B freestanding legal-move selector; not a complete GUI or player |
| Chess | Smallest executable computer-chess program under an approved rule contract | 4,248 B freestanding FEN-to-legal-move candidate |
| Pong | Smallest complete Pong game under a declared interaction contract | 1,728 B freestanding Linux TTY game |
| First-person light maze | Fewest bytes for a complete first-person maze game | Reference game and tests; category/title eligibility must be confirmed |
| Standalone executable | Smallest self-contained native executable with no user-space runtime dependencies | NASM ELF prototype; exact size pending CI |
| Remaining proposals | Individual titles from the record idea catalogue | Planned; title eligibility not assessed |

All title wording above is provisional. Guinness decides whether a title is suitable, how it is worded, what counts, and what evidence is required.

## What makes a suitable title

Guinness's published criteria say a title must be measurable, breakable, standardisable, verifiable, and focused on one clear variable. New proposals are also assessed for whether they are substantially different from existing records.

Official references:
- [What makes a Guinness World Records title?](https://www.guinnessworldrecords.com/records/what-makes-a-guinness-world-records-record-title)
- [Guinness World Records Japan — Application process](https://www.guinnessworldrecords.jp/records/the-application-process)
- [How are records measured?](https://www.guinnessworldrecords.com/records/how-are-records-measured)
- [How to collect and submit evidence](https://www.guinnessworldrecords.com/records/how-to-collect-and-submit-evidence)

## Official application workflow

1. Search the Guinness record database for an existing title and its comparison target.
2. If an appropriate title exists, apply to attempt that title. If none exists, submit a new-title proposal.
3. Wait for the application decision and the official record guidelines. Do not perform or describe an engineering benchmark as an official attempt before the guidelines arrive.
4. Freeze the exact program behavior, CPU, OS, ABI, executable format, runtime allowances, byte-counting method, and test conditions according to the approved guidelines.
5. Build the candidate and preserve source, toolchain, build commands, executable, byte count, SHA-256, disassembly, and independent test evidence.
6. Collect all evidence required by the specific guideline, including any witness statements, video, photographs, logs, and technical reports.
7. Submit the evidence through the official online process. Use “official record” or “certified” only after Guinness confirms the result.

The application process and evidence requirements are title-specific. The official guidelines take precedence over this repository's engineering assumptions.

## Required engineering work for every project

1. Survey existing records and prior art; distinguish official records from hobby-project claims.
2. Define the minimum behavior that still satisfies the proposed category.
3. Record all excluded rules and platform dependencies.
4. Keep a readable reference implementation and an independent verifier.
5. Minimize executable bytes, executable format, loader, runtime libraries, toolchain setup, and build environment together.
6. Rebuild and test in a clean environment; record exact outputs and hashes.
7. Preserve all failures, abandoned optimizations, and earlier measurements in chronological logs.

## Development-environment minimization

Prefer static HTML, plain C, NASM or similarly small assemblers, raw binaries, system calls, and short reproducible scripts. Avoid frameworks, package-manager trees, code generators, build daemons, and runtime dependencies unless required by the declared behavior. Keep test-only tools separate from the executable's runtime dependencies.

## Evidence classes

- **Experimental:** a local candidate or unverified measurement.
- **Reproduced:** CI or an independent verifier rebuilt the exact binary and passed the declared tests.
- **Submitted:** evidence has been sent under an accepted application.
- **Title approved:** Guinness has issued the rules/guideline for the attempt.
- **Certified:** Guinness has explicitly verified and awarded the record.

These statuses must not be conflated. The repository currently has no certified MINI-PROGRAMS record.
