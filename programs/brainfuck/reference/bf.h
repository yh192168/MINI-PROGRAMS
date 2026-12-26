#ifndef MINI_BF_H
#define MINI_BF_H
#include <stddef.h>
int bf_run(const char *code,size_t code_len,unsigned char *tape,size_t tape_len,
           const unsigned char *input,size_t input_len,unsigned char *output,
           size_t output_cap,size_t *output_len,unsigned long budget);
#endif
