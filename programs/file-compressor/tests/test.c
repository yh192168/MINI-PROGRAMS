#include "../reference/rle.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void) {
    unsigned char in[600],packed[1200],out[600];
    size_t n,m;
    memset(in,'A',300);memset(in+300,0,300);
    n=rle_encode(in,sizeof in,packed,sizeof packed);
    assert(n==6);
    m=rle_decode(packed,n,out,sizeof out);
    assert(m==sizeof in&&!memcmp(in,out,sizeof in));
    assert(rle_decode(packed,n-1,out,sizeof out)==(size_t)-1);
    assert(rle_encode(in,sizeof in,packed,2)==(size_t)-1);
    puts("RLE compressor tests passed");
    return 0;
}
