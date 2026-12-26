#ifndef MINI_BASE64_H
#define MINI_BASE64_H
#include <stddef.h>
size_t b64_encode(const unsigned char *in,size_t n,char *out,size_t cap);
size_t b64_decode(const char *in,size_t n,unsigned char *out,size_t cap);
#endif
