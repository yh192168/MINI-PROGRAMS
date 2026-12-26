#ifndef MINI_RLE_H
#define MINI_RLE_H
#include <stddef.h>
size_t rle_encode(const unsigned char *in,size_t n,unsigned char *out,size_t cap);
size_t rle_decode(const unsigned char *in,size_t n,unsigned char *out,size_t cap);
#endif
