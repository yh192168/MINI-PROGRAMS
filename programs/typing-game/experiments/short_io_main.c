#include "../reference/typing.h"

struct Timespec { long seconds, nanoseconds; };

static inline __attribute__((always_inline)) long syscall3(
    long number, long first, long second, long third) {
    long result;
    __asm__ volatile ("syscall" : "=a"(result)
        : "a"(number), "D"(first), "S"(second), "d"(third)
        : "rcx", "r11", "memory");
    return result;
}

static char *append_number(char *out, uint64_t value) {
    char reversed[20];
    unsigned count = 0;
    do {
        reversed[count++] = (char)('0' + value % 10u);
        value /= 10u;
    } while (value);
    while (count) *out++ = reversed[--count];
    return out;
}

static __attribute__((noreturn)) void exit_now(unsigned status) {
    (void)syscall3(60, (long)status, 0, 0);
    __builtin_unreachable();
}

__attribute__((noreturn)) void _start(void) {
    static const char prompt[] = "Type: " TYPING_TARGET "\n";
    char input[64], output[112];
    struct Timespec start, end;
    long result = syscall3(1, 1, (long)prompt, sizeof prompt - 1);
    if (result != (long)(sizeof prompt - 1)) exit_now(1);
    if (syscall3(228, 1, (long)&start, 0) < 0) exit_now(1);

    long received = syscall3(0, 0, (long)input, sizeof input);
    if (received <= 0) exit_now(1);
    unsigned length = 0;
    int line_complete = 0;
    for (long i = 0; i < received; ++i) {
        if (input[i] == '\n' || input[i] == '\r') {
            line_complete = 1;
            break;
        }
        ++length;
    }
    if (!line_complete) exit_now(1);
    if (syscall3(228, 1, (long)&end, 0) < 0) exit_now(1);

    long seconds = end.seconds - start.seconds;
    long nanoseconds = end.nanoseconds - start.nanoseconds;
    if (nanoseconds < 0) {
        --seconds;
        nanoseconds += 1000000000L;
    }
    if (seconds < 0) exit_now(1);
    uint64_t elapsed = (uint64_t)seconds * 1000u
                     + (uint64_t)nanoseconds / 1000000u;
    if (!elapsed) elapsed = 1;

    unsigned correct = typing_correct(input, length);
    unsigned accuracy = typing_accuracy(correct, TYPING_TARGET_LENGTH);
    unsigned wpm = typing_wpm(correct, elapsed);
    char *p = output;
#define TEXT(s) do { const char *q = (s); while (*q) *p++ = *q++; } while (0)
    TEXT("Correct: ");
    p = append_number(p, correct);
    TEXT("/");
    p = append_number(p, TYPING_TARGET_LENGTH);
    TEXT(" Accuracy: ");
    p = append_number(p, accuracy);
    TEXT("% Time: ");
    p = append_number(p, elapsed);
    TEXT(" ms WPM: ");
    p = append_number(p, wpm);
    *p++ = '\n';
#undef TEXT
    result = syscall3(1, 1, (long)output, p - output);
    exit_now(result == p - output ? 0 : 1);
}
