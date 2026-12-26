#include "rle.h"

static unsigned repeated(const uint8_t *input, unsigned length, unsigned at) {
    unsigned count = 1;
    while (count < 128 && at + count < length &&
           input[at + count] == input[at])
        ++count;
    return count;
}

int rle_compress(const uint8_t *input, unsigned input_length,
                 uint8_t *output, unsigned output_capacity,
                 unsigned *output_length) {
    unsigned in = 0, out = 1;
    if (!input || !output || !output_length || input_length > 127 ||
        !output_capacity)
        return -1;
    output[0] = (uint8_t)input_length;

    while (in < input_length) {
        unsigned run = repeated(input, input_length, in);
        if (run >= 3) {
            if (out + 2 > output_capacity) return -1;
            output[out++] = (uint8_t)(0x80u | (run - 1));
            output[out++] = input[in];
            in += run;
        } else {
            unsigned start = in;
            in += run;
            while (in < input_length && in - start < 128) {
                run = repeated(input, input_length, in);
                if (run >= 3) break;
                if (run > 128 - (in - start))
                    run = 128 - (in - start);
                in += run;
            }
            {
                unsigned count = in - start;
                if (out + 1 + count > output_capacity) return -1;
                output[out++] = (uint8_t)(count - 1);
                for (unsigned i = start; i < in; ++i)
                    output[out++] = input[i];
            }
        }
    }

    *output_length = out;
    return 0;
}

int rle_decompress(const uint8_t *input, unsigned input_length,
                   uint8_t *output, unsigned output_capacity,
                   unsigned *output_length) {
    unsigned in = 1, out = 0, expected;
    if (!input || !output || !output_length || !input_length)
        return -1;
    expected = input[0];
    if (expected > 127 || output_capacity < expected)
        return -1;

    while (in < input_length) {
        unsigned control = input[in++];
        unsigned count = (control & 127u) + 1u;
        if (count > expected - out) return -1;
        if (control & 128u) {
            if (in >= input_length) return -1;
            {
                uint8_t value = input[in++];
                for (unsigned i = 0; i < count; ++i) output[out++] = value;
            }
        } else {
            if (count > input_length - in) return -1;
            for (unsigned i = 0; i < count; ++i) output[out++] = input[in++];
        }
    }

    if (out != expected) return -1;
    *output_length = out;
    return 0;
}
