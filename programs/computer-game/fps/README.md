# Minimal First-Person Light Maze

YH192-Studio project in the MINI-PROGRAMS series.

A tiny first-person maze game with abstract light-orb targets. It uses no realistic weapons, combatants, or injury depiction. The player navigates a small maze and sends a short light pulse to tag three glowing targets.

## Controls

- W / S: move forward / backward
- A / D: rotate left / right
- F: emit a light pulse
- Q: quit

The first implementation is a line-oriented terminal prototype with an integer raycaster. It is deliberately turn-based to keep the input/runtime contract small.

## Current scope

- First-person pseudo-3D view
- 8x8 fixed maze
- Integer-only direction and ray stepping
- Three stationary targets
- Wall collision and line-of-sight target detection
- Score and completion condition

The complete executable includes the game core, renderer, keyboard/line input, maze state, target logic, scoring, and completion screen. The measurement script builds the reference terminal version with the shared size-oriented Linux toolchain. The next optimization stages are a freestanding Linux syscall frontend and a raw DOS COM / 16-bit assembly experiment.

## Prior art and Guinness scope

The official Guinness World Records page for [“Fewest bytes for a first-person shooter (FPS) videogame”](https://www.guinnessworldrecords.com/world-records/421923-fewest-bytes-for-a-first-person-shooter-fps-videogame) lists .kkrieger (2004) at **97,280 bytes**. This light-orb maze prototype does not assume it qualifies for that exact FPS title: it has no conventional combat or weapon mechanic and is defined as a first-person maze/target game. Guinness must confirm the suitable title, eligibility, byte-counting rules, and evidence requirements before any official attempt.

No Guinness title has been approved and no record is claimed.
