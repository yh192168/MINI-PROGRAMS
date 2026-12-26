#include "../reference/maze.h"

static inline __attribute__((always_inline)) long syscall3(
    long number, long first, long second, long third) {
    long result;
    __asm__ volatile ("syscall" : "=a"(result)
        : "a"(number), "D"(first), "S"(second), "d"(third)
        : "rcx", "r11", "memory");
    return result;
}

static __attribute__((noreturn)) void exit_now(unsigned status) {
    (void)syscall3(60, (long)status, 0, 0);
    __builtin_unreachable();
}

__attribute__((noreturn)) void _start(void) {
    uint8_t input[4];
    Maze maze;
    if (syscall3(0, 0, (long)input, sizeof input) != sizeof input)
        exit_now(1);

    uint32_t seed = (uint32_t)input[0]
                  | (uint32_t)input[1] << 8
                  | (uint32_t)input[2] << 16
                  | (uint32_t)input[3] << 24;
    if (maze_generate(seed, &maze)) exit_now(1);
    exit_now(syscall3(1, 1, (long)maze.openings, sizeof maze.openings)
             == sizeof maze.openings ? 0 : 1);
}
