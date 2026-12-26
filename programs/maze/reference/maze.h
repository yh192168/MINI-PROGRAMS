#ifndef MINI_PROGRAMS_MAZE_H
#define MINI_PROGRAMS_MAZE_H
#include <stdint.h>

enum {
    MAZE_NORTH = 1,
    MAZE_EAST  = 2,
    MAZE_SOUTH = 4,
    MAZE_WEST  = 8
};

typedef struct {
    uint8_t openings[64];
} Maze;

/* Deterministic 8x8 perfect maze. Seed zero selects a fixed non-zero seed. */
int maze_generate(uint32_t seed, Maze *maze);

#endif
