#ifndef MINI_TINY_CODEC_H
#define MINI_TINY_CODEC_H
#include <stddef.h>
#include <stdint.h>
size_t uleb_encode(uint64_t value,unsigned char out[10]);
int uleb_decode(const unsigned char *in,size_t n,uint64_t *value,size_t *used);
uint64_t zigzag_encode(int64_t value);
int64_t zigzag_decode(uint64_t value);
#endif
