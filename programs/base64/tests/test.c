#include "../reference/base64.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void){
 const unsigned char raw[]="hello";char enc[16];unsigned char dec[16];size_t n,m;
 n=b64_encode(raw,5,enc,sizeof enc);assert(n==8&&!strcmp(enc,"aGVsbG8="));
 assert(b64_encode((const unsigned char *)"f",1,enc,sizeof enc)==4&&!strcmp(enc,"Zg=="));
 assert(b64_encode((const unsigned char *)"fo",2,enc,sizeof enc)==4&&!strcmp(enc,"Zm8="));
 m=b64_decode(enc,n,dec,sizeof dec);assert(m==5&&!memcmp(raw,dec,5));
 assert(b64_decode("aGVsbG8!",8,dec,sizeof dec)==(size_t)-1);
 assert(b64_decode("aGVsbG8=",8,dec,2)==(size_t)-1);
 puts("Base64 tests passed");return 0;
}
