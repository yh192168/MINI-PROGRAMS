# Tetris tests

Compile and run the deterministic rule-kernel tests with:

```sh
cc -std=c11 -O2 -Wall -Wextra -Wpedantic programs/computer-game/tetris/reference/tetris.c programs/computer-game/tetris/tests/test.c -o /tmp/tetris-test
/tmp/tetris-test
```
