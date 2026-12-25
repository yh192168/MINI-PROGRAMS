# Record specification draft: minimal first-person light-maze game

## Working title

Smallest complete first-person maze target game.

## Game contract

A single-player, first-person perspective maze game. The player navigates an enclosed maze and tags three abstract light-orb targets using a non-realistic light pulse. The game must render a first-person view, accept input, prevent movement through walls, detect target visibility, update score, and display completion.

This is an abstract target-tag game, not a realistic weapons simulation. The project does not claim that this behavior satisfies Guinness's existing FPS videogame title.

## Included in the measured artifact

- Complete executable file, including entry point and required runtime code.
- Renderer, input handling, maze state, movement, target detection, score, and completion.
- Any embedded map, direction tables, or data needed to play.

## Excluded from the measured artifact

- Compiler, assembler, test harness, external reference implementation, source files, and documentation, provided they are not needed to execute the game.
- Host operating system and firmware, provided the required platform is stated and the executable does not rely on an undeclared external game runtime.

## Measurement

Report exact file byte count and SHA-256. State CPU architecture, executable format, operating-system interface, compiler/assembler version, flags, and runtime dependencies. Do not compare different game contracts or executable formats as if they were equivalent.

## Verification

A separate test harness checks wall collision, rotation, movement, target visibility, scoring, and completion. A clean build must reproduce the reported binary hash. The command-line frontend must also pass a deterministic smoke test.

## Guinness submission

The official Guinness page for “Fewest bytes for a first-person shooter (FPS) videogame” lists .kkrieger at 97,280 bytes (2004). This project's abstract maze/target behavior is not assumed to meet that existing title. Contact Guinness World Records to determine whether the project qualifies for that title or needs a distinct proposal, and obtain the official byte-counting and evidence rules before any record claim.
