#include "rle.h"
#include <stdint.h>
size_t rle_encode(const unsigned char *in,size_t n,unsigned char *out,size_t cap) {
    size_t i=0,o=0;
    if((!in&&n)||!out) return SIZE_MAX;
    while(i<n) {
        size_t run=1;
        while(i+run<n&&in[i+run]==in[i]&&run<255) ++run;
        if(o>cap||cap-o<2) return SIZE_MAX;
        out[o++]=(unsigned char)run;out[o++]=in[i];i+=run;
    }
    return o;
}
size_t rle_decode(const unsigned char *in,size_t n,unsigned char *out,size_t cap) {
    size_t i=0,o=0;
    if((!in&&n)||!out||(n&1)) return SIZE_MAX;
    while(i<n) {
        size_t run=in[i++];
        unsigned char value=in[i++];
        size_t j;
        if(!run||o>cap||run>cap-o) return SIZE_MAX;
        for(j=0;j<run;j++) out[o++]=value;
    }
    return o;
}
