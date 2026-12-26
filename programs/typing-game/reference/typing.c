#include "typing.h"

unsigned typing_correct(const char *input, unsigned input_length) {
    unsigned correct = 0;
    if (!input) return 0;
    for (unsigned i = 0; i < input_length && i < TYPING_TARGET_LENGTH; ++i)
        correct += input[i] == TYPING_TARGET[i];
    return correct;
}

unsigned typing_accuracy(unsigned correct, unsigned target_length) {
    if (!target_length) return 0;
    if (correct > target_length) correct = target_length;
    return correct * 100u / target_length;
}

unsigned typing_wpm(unsigned correct, uint64_t elapsed_milliseconds) {
    if (!elapsed_milliseconds) return 0;
    return (unsigned)(((uint64_t)correct * 12000u) / elapsed_milliseconds);
}
