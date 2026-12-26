#include "../reference/rle.h"
#include <assert.h>
#include <stdio.h>

static void roundtrip(const uint8_t *input, unsigned length) {
    uint8_t packed[129], restored[127];
    unsigned packed_length = 0, restored_length = 0;
    assert(rle_compress(input, length, packed, sizeof packed, &packed_length) == 0);
    assert(packed_length >= 1 && packed_length <= 129);
    assert(rle_decompress(packed, packed_length, restored, sizeof restored,
                          &restored_length) == 0);
    assert(restored_length == length);
    for (unsigned i = 0; i < length; ++i) assert(restored[i] == input[i]);
}

int main(void) {
    uint8_t empty[1] = {0};
    uint8_t same[127], pairs[127], sequence[127];
    uint8_t packed[129], output[127];
    unsigned packed_length = 0, output_length = 0;

    roundtrip(empty, 0);
    for (unsigned i = 0; i < 127; ++i) {
        same[i] = 'A';
        pairs[i] = (uint8_t)(i / 2);
        sequence[i] = (uint8_t)i;
    }
    roundtrip(same, 127);
    roundtrip(pairs, 127);
    roundtrip(sequence, 127);

    assert(rle_compress(sequence, 127, packed, sizeof packed, &packed_length) == 0);
    assert(rle_decompress(packed, packed_length, output, sizeof output,
                          &output_length) == 0);
    assert(output_length == 127);

    assert(rle_compress(sequence, 128, packed, sizeof packed, &packed_length) == -1);
    assert(rle_compress(sequence, 127, packed, 0, &packed_length) == -1);
    assert(rle_compress(sequence, 1, packed, sizeof packed, 0) == -1);
    assert(rle_decompress(0, 1, output, sizeof output, &output_length) == -1);
    assert(rle_decompress(packed, 0, output, sizeof output, &output_length) == -1);

    {
        const uint8_t short_run[] = {3, 0x82};
        const uint8_t overrun[] = {2, 0x02, 'A', 'B', 'C'};
        const uint8_t truncated_literal[] = {3, 0x02, 'A'};
        const uint8_t trailing[] = {1, 0x00, 'A', 0x00, 'B'};
        assert(rle_decompress(short_run, sizeof short_run, output, sizeof output,
                              &output_length) == -1);
        assert(rle_decompress(overrun, sizeof overrun, output, sizeof output,
                              &output_length) == -1);
        assert(rle_decompress(truncated_literal, sizeof truncated_literal,
                              output, sizeof output, &output_length) == -1);
        assert(rle_decompress(trailing, sizeof trailing, output, sizeof output,
                              &output_length) == -1);
    }

    puts("RLE reference tests: PASS");
    return 0;
}
