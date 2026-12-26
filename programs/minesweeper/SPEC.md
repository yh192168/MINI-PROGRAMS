# Minesweeper v0.1

- Board: 9×9 cells with 10 mines.
- A seeded xorshift generator places mines, avoiding the first-click cell.
- Every safe cell stores adjacent mine count 0–8.
- Revealing a mine loses; revealing all safe cells wins.
- Automatic zero-region flood fill is a separate future optimization.
