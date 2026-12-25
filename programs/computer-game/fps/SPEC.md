# Record specification draft: minimal first-person game

## Working title
Fewest bytes for a fully playable first-person maze target game.

## Game contract
A single-player, first-person perspective maze game. The player must navigate an enclosed maze and tag three abstract light-orb targets using a non-realistic light pulse. The game must render a first-person view, accept input, prevent movement through walls, detect target visibility, update score, and display completion.

## Included in the measured artifact
- Complete executable file, including entry point and required runtime code.
- Renderer, input handling, maze state, movement, target detection, score, and completion.
- Any embedded map, tables, or data needed to play.

## Excluded from the measured artifact
- Compiler, assembler, test harness, external reference implementation, source files, and documentation, provided they are not needed to execute the game.
- Host operating system and firmware, provided the required platform is stated and the executable does not rely on an undeclared external game runtime.

## Measurement
Report exact file byte count and SHA-256. State CPU architecture, executable format, operating-system interface, compiler/assembler version, flags, and runtime dependencies. Do not compare different game contracts or executable formats as if they were equivalent.

## Verification
A separate test harness checks wall collision, rotation, movement, target visibility, scoring, and completion. A clean build must reproduce the reported binary hash.

## Guinness submission
This is a draft engineering definition, not an approved Guinness title or guideline. Contact Guinness World Records to confirm the title wording, eligibility, byte-counting rules, required evidence, and whether this game qualifies as an FPS before making any record claim.
