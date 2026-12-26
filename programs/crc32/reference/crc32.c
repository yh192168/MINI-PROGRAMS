#include "crc32.h"
uint32_t mini_crc32(const void *data,size_t n){
 const unsigned char *p=(const unsigned char*)data;uint32_t c=0xFFFFFFFFu;size_t i;unsigned k;
 for(i=0;i<n;i++){c^=p[i];for(k=0;k<8;k++)c=(c>>1)^((c&1)?0xEDB88320u:0);}
 return c^0xFFFFFFFFu;
}
