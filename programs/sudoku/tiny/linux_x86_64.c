#include "../reference/sudoku.h"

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
    Sudoku puzzle, solution;
    uint8_t output[82];
    if (syscall3(0, 0, (long)puzzle.cells, 81) != 81)
        exit_now(1);
    int status = sudoku_solve(&puzzle, &solution);
    if (status < 0) exit_now(1);
    output[0] = (uint8_t)status;
    for (unsigned i = 0; i < 81; ++i)
        output[i + 1] = status ? solution.cells[i] : 0;
    exit_now(syscall3(1, 1, (long)output, sizeof output) == sizeof output ? 0 : 1);
}
