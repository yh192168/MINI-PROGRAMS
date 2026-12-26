#ifndef MINI_FORTH_H
#define MINI_FORTH_H
#include <stddef.h>
int forth_run(const char *src,int *stack,size_t cap,size_t *depth,int *out,size_t out_cap,size_t *out_len);
#endif
