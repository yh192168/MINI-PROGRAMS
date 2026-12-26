#include "../reference/rle.h"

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
    uint8_t header[2], input[129], output[130];
    unsigned output_length = 0;
    if (syscall3(0, 0, (long)header, 2) != 2) exit_now(1);
    if (header[1] > 129) exit_now(2);
    if (header[1] && syscall3(0, 0, (long)input, header[1]) != header[1])
        exit_now(1);

    if (header[0] == 0) {
        if (header[1] > 127 ||
            rle_compress(input, header[1], output + 1, 129, &output_length))
            exit_now(2);
    } else if (header[0] == 1) {
        if (rle_decompress(input, header[1], output + 1, 127, &output_length))
            exit_now(2);
    } else {
        exit_now(2);
    }

    output[0] = (uint8_t)output_length;
    exit_now(syscall3(1, 1, (long)output, output_length + 1) == output_length + 1
             ? 0 : 1);
}
