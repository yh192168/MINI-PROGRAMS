#include "../reference/maze.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static unsigned bit_count(uint8_t value) {
    unsigned count = 0;
    while (value) {
        count += value & 1u;
        value >>= 1;
    }
    return count;
}

static void verify(const Maze *maze) {
    uint8_t seen[64] = {0};
    uint8_t queue[64];
    unsigned first = 0, last = 0, openings = 0;

    for (unsigned cell = 0; cell < 64; ++cell) {
        unsigned x = cell & 7u, y = cell >> 3;
        uint8_t m = maze->openings[cell];
        assert(!(m & 0xf0));
        if (!y) assert(!(m & MAZE_NORTH));
        if (x == 7) assert(!(m & MAZE_EAST));
        if (y == 7) assert(!(m & MAZE_SOUTH));
        if (!x) assert(!(m & MAZE_WEST));
        openings += bit_count(m);
        if (m & MAZE_NORTH) assert(maze->openings[cell - 8] & MAZE_SOUTH);
        if (m & MAZE_EAST) assert(maze->openings[cell + 1] & MAZE_WEST);
        if (m & MAZE_SOUTH) assert(maze->openings[cell + 8] & MAZE_NORTH);
        if (m & MAZE_WEST) assert(maze->openings[cell - 1] & MAZE_EAST);
    }
    assert(openings == 126); /* A tree on 64 vertices has 63 undirected edges. */

    seen[0] = 1;
    queue[last++] = 0;
    while (first < last) {
        unsigned cell = queue[first++];
        uint8_t m = maze->openings[cell];
        unsigned next[4] = {cell - 8, cell + 1, cell + 8, cell - 1};
        const uint8_t bits[4] = {MAZE_NORTH, MAZE_EAST, MAZE_SOUTH, MAZE_WEST};
        for (unsigned d = 0; d < 4; ++d) {
            if ((m & bits[d]) && !seen[next[d]]) {
                seen[next[d]] = 1;
                queue[last++] = (uint8_t)next[d];
            }
        }
    }
    assert(last == 64);
}

int main(void) {
    Maze a, b, c;
    assert(maze_generate(1, 0) == -1);
    assert(maze_generate(1, &a) == 0);
    assert(maze_generate(1, &b) == 0);
    assert(!memcmp(&a, &b, sizeof a));
    verify(&a);
    assert(maze_generate(0, &a) == 0);
    assert(maze_generate(UINT32_C(0x6d2b79f5), &b) == 0);
    assert(!memcmp(&a, &b, sizeof a));
    verify(&a);

    for (uint32_t seed = 1; seed <= 256; ++seed) {
        assert(maze_generate(seed * UINT32_C(0x9e3779b9), &c) == 0);
        verify(&c);
    }
    puts("Maze reference tests: PASS (258 perfect mazes)");
    return 0;
}
