#include "../reference/life.h"

typedef struct {
    uint8_t generations;
    LifeGrid grid;
} Packet;

_Static_assert(sizeof(Packet) == 9, "Life packet must be exactly nine bytes");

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
    Packet packet;
    if (syscall3(0, 0, (long)&packet, sizeof packet) != sizeof packet)
        exit_now(1);

    while (packet.generations--)
        (void)life_step(&packet.grid, &packet.grid);

    exit_now(syscall3(1, 1, (long)&packet.grid, 8) == 8 ? 0 : 1);
}
