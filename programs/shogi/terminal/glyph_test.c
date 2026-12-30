#define MINI_SHOGI_GLYPH_FAST 1
#define MINI_SHOGI_VALID_GLYPH_CODES 1
#include "tiny_terminal.c"

int main(void)
{
    static const char upper[] = ".PLNSGBRKTMCVHD";
    for (unsigned kind = 0; kind <= DRAGON; ++kind) {
        if (glyph(kind) != upper[kind])
            return 1;
        if (kind != EMPTY && glyph(WHITE_BIT | kind) != (char)(upper[kind] + 32))
            return 2;
    }
    return 0;
}
