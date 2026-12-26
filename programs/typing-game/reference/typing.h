#ifndef MINI_TYPING_H
#define MINI_TYPING_H
typedef struct { unsigned correct, total, accuracy_percent, wpm_milli; } TypingResult;
int typing_evaluate(const char *target, const char *typed, unsigned elapsed_ms, TypingResult *out);
#endif
