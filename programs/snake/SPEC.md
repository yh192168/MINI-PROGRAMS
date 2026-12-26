# Snake v0.1

- Board: 20×20, fixed boundaries.
- Snake body is an ordered list of grid coordinates.
- Each step moves one cell. Food increases length by one and is relocated using a seeded PRNG.
- Wall collision or self collision ends the game.
- Input is a direction; immediate reversal is rejected.
