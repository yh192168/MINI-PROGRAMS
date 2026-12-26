#include "password.h"
static const char alphabet[]="ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
int password_generate(const unsigned char *r,size_t n,char *out,size_t len) {
    size_t i=0,o=0;
    if((!r&&n)||!out) return 0;
    while(i<n&&o<len) {
        unsigned v=r[i++];
        if(v>=248) continue;
        out[o++]=alphabet[v%62];
    }
    if(o!=len) return 0;
    out[o]=0;
    return 1;
}
