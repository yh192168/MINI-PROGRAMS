#include "../reference/sha256.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static void hex(const unsigned char *p,char *s){static const char h[]="0123456789abcdef";int i;for(i=0;i<32;i++){s[2*i]=h[p[i]>>4];s[2*i+1]=h[p[i]&15];}s[64]=0;}
int main(void){
 unsigned char d[32];char out[65];
 mini_sha256("abc",3,d);hex(d,out);
 assert(!strcmp(out,"ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad"));
 mini_sha256("",0,d);hex(d,out);
 assert(!strcmp(out,"e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855"));
 puts("SHA-256 known-answer tests passed");return 0;
}
