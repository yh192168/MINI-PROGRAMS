#include "codec.h"
size_t uleb_encode(uint64_t v,unsigned char out[10]){
 size_t n=0;do{unsigned char b=(unsigned char)(v&127);v>>=7;if(v)b|=128;out[n++]=b;}while(v);return n;
}
int uleb_decode(const unsigned char *in,size_t n,uint64_t *v,size_t *used){
 uint64_t x=0;unsigned shift=0;size_t i;
 if(!in||!v||!used)return 0;
 for(i=0;i<n&&i<10;i++){
  unsigned char b=in[i];
  if(shift==63&&(b&126))return 0;
  x|=(uint64_t)(b&127)<<shift;
  if(!(b&128)){*v=x;*used=i+1;return 1;}
  shift+=7;
 }
 return 0;
}
uint64_t zigzag_encode(int64_t v){return ((uint64_t)v<<1)^(uint64_t)(v>>63);}
int64_t zigzag_decode(uint64_t v){return (int64_t)((v>>1)^(uint64_t)-(int64_t)(v&1));}
