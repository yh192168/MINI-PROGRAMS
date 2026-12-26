#include "../reference/crc32.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void){assert(mini_crc32("123456789",9)==0xCBF43926u);assert(mini_crc32("",0)==0);puts("CRC-32 tests passed");return 0;}
