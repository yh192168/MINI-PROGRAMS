#ifndef MINI_PASSWORD_H
#define MINI_PASSWORD_H
#include <stddef.h>
int password_generate(const unsigned char *random,size_t random_len,char *out,size_t length);
#endif
