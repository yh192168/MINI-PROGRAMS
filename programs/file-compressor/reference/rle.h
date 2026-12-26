#ifndef MINI_PROGRAMS_RLE_H
#define MINI_PROGRAMS_RLE_H
#include <stdint.h>

/* Input is limited to 127 bytes so the encoded stream fits in 129 bytes. */
int rle_compress(const uint8_t *input, unsigned input_length,
                 uint8_t *output, unsigned output_capacity,
                 unsigned *output_length);
int rle_decompress(const uint8_t *input, unsigned input_length,
                   uint8_t *output, unsigned output_capacity,
                   unsigned *output_length);
#endif
