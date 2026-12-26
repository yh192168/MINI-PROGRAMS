#include "../reference/ocr.h"
#include <assert.h>
#include <stdio.h>
int main(void) {
    const char zero[5][4]={"###","#.#","#.#","#.#","###"};
    const char seven[5][4]={"###","..#","..#","..#","..#"};
    const char bad[5][4]={"###","###","###","###","###"};
    assert(ocr_digit(zero)==0);
    assert(ocr_digit(seven)==7);
    assert(ocr_digit(bad)==-1);
    puts("3x5 OCR tests passed");
    return 0;
}
