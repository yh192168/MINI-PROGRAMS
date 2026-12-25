# Minimal First-Person Game

YH192-Studio project in the MINI-PROGRAMS series.

A tiny first-person maze game with abstract light-orb targets. It uses no realistic weapons, combatants, or injury depiction. The player navigates a small maze and sends a short light pulse to tag three glowing targets.

## Controls

- W / S: move forward / backward
- A / D: rotate left / right
- F: emit a light pulse
- Q: quit

The first implementation is a line-oriented terminal prototype with an integer raycaster. It is deliberately turn-based to keep the input/runtime contract small. A first CI failure was caused by a mistaken test expectation for a wall-blocked move; the corrected test now asserts that the player remains at (2,1).

## Current scope

- First-person pseudo-3D view
- 8x8 fixed maze
- Integer-only direction and ray stepping
- Three stationary targets
- Wall collision and line-of-sight target detection
- Score and completion condition

## Size work

The reference core and terminal front-end are separate. The next optimization stages are a freestanding Linux syscall frontend, a raw DOS COM / 16-bit assembly experiment, and direct binary-size comparisons. The size record includes the complete playable executable for the declared platform, not only the renderer or move routine.

The Guinness World Records listing for "Fewest bytes for a first-person shooter (FPS) videogame" currently displays .kkrieger at 97,280 bytes. This project is an independent attempt; no Guinness record has been approved or certified.
