#include "../reference/password.h"

static inline __attribute__((always_inline)) long syscall3(
    long number, long first, long second, long third) {
    long result;
    __asm__ volatile ("syscall" : "=a"(result)
        : "a"(number), "D"(first), "S"(second), "d"(third)
        : "rcx", "r11", "memory");
    return result;
}

static int kernel_random(void *context, uint8_t *buffer, unsigned length) {
    unsigned received = 0;
    (void)context;
    while (received < length) {
        long count = syscall3(318, (long)(buffer + received),
                              length - received, 0);
        if (count <= 0) return -1;
        received += (unsigned)count;
    }
    return 0;
}

static __attribute__((noreturn)) void exit_now(unsigned status) {
    (void)syscall3(60, (long)status, 0, 0);
    __builtin_unreachable();
}

__attribute__((noreturn)) void _start(void) {
    uint8_t length;
    char output[255];
    if (syscall3(0, 0, (long)&length, 1) != 1) exit_now(1);
    if (!length) exit_now(2);
    if (password_generate(length, kernel_random, 0, output)) exit_now(1);
    exit_now(syscall3(1, 1, (long)output, length) == length ? 0 : 1);
}
