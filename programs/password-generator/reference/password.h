#ifndef MINI_PROGRAMS_PASSWORD_H
#define MINI_PROGRAMS_PASSWORD_H
#include <stdint.h>

typedef int (*PasswordRandomFill)(void *context, uint8_t *buffer, unsigned length);

/* Uniform alphanumeric password; returns 0 on success, -1 on invalid input/RNG error. */
int password_generate(unsigned length, PasswordRandomFill fill,
                      void *context, char *output);
#endif
