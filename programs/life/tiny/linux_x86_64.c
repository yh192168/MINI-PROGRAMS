#include "../reference/life.h"
static unsigned char input[9];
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
    LifeGrid current, next;
    unsigned received = 0;
    while (received < sizeof input) {
        long count = syscall3(0, 0, (long)(input + received),
                              (long)(sizeof input - received));
        if (count <= 0) exit_now(1);
        received += (unsigned)count;
    }
    for (unsigned y = 0; y < 8; ++y) current.rows[y] = input[y + 1];
    for (unsigned step = 0; step < input[0]; ++step) {
        (void)life_step(&current, &next);
        current = next;
    }
    unsigned sent = 0;
    while (sent < 8) {
        long count = syscall3(1, 1, (long)(current.rows + sent), 8 - sent);
        if (count <= 0) exit_now(1);
        sent += (unsigned)count;
    }
    exit_now(0);
}
