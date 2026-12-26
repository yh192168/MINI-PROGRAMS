#include "../reference/codec.h"
#include <assert.h>
#include <stdio.h>
int main(void){
 unsigned char b[10];uint64_t v;size_t n,u;
 n=uleb_encode(624485,b);assert(n==3&&b[0]==0xE5&&b[1]==0x8E&&b[2]==0x26);
 assert(uleb_decode(b,n,&v,&u)&&v==624485&&u==3);
 assert(zigzag_decode(zigzag_encode(-123))==-123);
 assert(zigzag_decode(zigzag_encode(456))==456);
 assert(!uleb_decode(b,1,&v,&u));
 puts("Tiny codec tests passed");return 0;
}
