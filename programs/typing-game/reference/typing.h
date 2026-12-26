#ifndef MINI_PROGRAMS_TYPING_H
#define MINI_PROGRAMS_TYPING_H
#include <stdint.h>
#define TYPING_TARGET "SMALL CODE BUILDS FAST"
#define TYPING_TARGET_LENGTH 22u
unsigned typing_correct(const char *input, unsigned input_length);
unsigned typing_accuracy(unsigned correct, unsigned target_length);
unsigned typing_wpm(unsigned correct, uint64_t elapsed_milliseconds);
#endif
