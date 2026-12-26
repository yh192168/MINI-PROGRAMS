#include "maze.h"

static uint32_t random32(uint32_t *state) {
    uint32_t x = *state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *state = x;
    return x;
}

int maze_generate(uint32_t seed, Maze *maze) {
    uint8_t visited[64] = {0};
    uint8_t stack[64];
    unsigned depth = 0;

    if (!maze) return -1;
    if (!seed) seed = UINT32_C(0x6d2b79f5);
    for (unsigned i = 0; i < 64; ++i) maze->openings[i] = 0;

    visited[0] = 1;
    stack[depth++] = 0;
    while (depth) {
        unsigned cell = stack[depth - 1];
        unsigned x = cell & 7u;
        unsigned y = cell >> 3;
        uint8_t directions[4];
        unsigned count = 0;

        if (y && !visited[cell - 8]) directions[count++] = MAZE_NORTH;
        if (x < 7 && !visited[cell + 1]) directions[count++] = MAZE_EAST;
        if (y < 7 && !visited[cell + 8]) directions[count++] = MAZE_SOUTH;
        if (x && !visited[cell - 1]) directions[count++] = MAZE_WEST;

        if (!count) {
            --depth;
            continue;
        }

        unsigned direction = directions[random32(&seed) % count];
        unsigned next = direction == MAZE_NORTH ? cell - 8
                      : direction == MAZE_EAST  ? cell + 1
                      : direction == MAZE_SOUTH ? cell + 8
                                                : cell - 1;
        unsigned reverse = direction == MAZE_NORTH ? MAZE_SOUTH
                        : direction == MAZE_EAST  ? MAZE_WEST
                        : direction == MAZE_SOUTH ? MAZE_NORTH
                                                  : MAZE_EAST;

        maze->openings[cell] |= (uint8_t)direction;
        maze->openings[next] |= (uint8_t)reverse;
        visited[next] = 1;
        stack[depth++] = (uint8_t)next;
    }
    return 0;
}
