# Maze Generator v0.1

- Logical cells: 11×11.
- Storage: 21×21 character grid; '#' is wall and space is passage.
- Start: cell (0,0), rendered at (1,1).
- Exit: cell (10,10), rendered at (19,19).
- Generator: seeded xorshift + iterative randomized depth-first search.
- Output invariant: all 121 logical cells are connected, and the spanning tree has exactly 120 internal passages. The rendered grid therefore has 241 passable cells including connector cells and endpoints.
