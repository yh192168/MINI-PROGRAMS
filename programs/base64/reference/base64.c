#include "base64.h"
#include <stdint.h>
#include <string.h>
static const char tab[]="ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
static int val(unsigned char c){
 if(c>='A'&&c<='Z')return c-'A';
 if(c>='a'&&c<='z')return c-'a'+26;
 if(c>='0'&&c<='9')return c-'0'+52;
 if(c=='+')return 62;if(c=='/')return 63;return -1;
}
size_t b64_encode(const unsigned char *in,size_t n,char *out,size_t cap){
 size_t need=((n+2)/3)*4,i=0,o=0;
 if((!in&&n)||!out||cap<need+1)return (size_t)-1;
 while(i<n){
  size_t rem=n-i;
  uint32_t a=in[i++],b=rem>1?in[i++]:0,c=rem>2?in[i++]:0;
  out[o++]=tab[a>>2];out[o++]=tab[((a&3)<<4)|(b>>4)];
  out[o++]=rem>1?tab[((b&15)<<2)|(c>>6)]:'=';
  out[o++]=rem>2?tab[c&63]:'=';
 }
 out[o]=0;return o;
}
size_t b64_decode(const char *in,size_t n,unsigned char *out,size_t cap){
 size_t i,o=0;if(!in||!out||(n&3))return (size_t)-1;
 for(i=0;i<n;i+=4){
  int a=val((unsigned char)in[i]),b=val((unsigned char)in[i+1]);
  int c=in[i+2]=='='?-2:val((unsigned char)in[i+2]);
  int d=in[i+3]=='='?-2:val((unsigned char)in[i+3]);
  int last=i+4==n;
  if(a<0||b<0||c==-1||d==-1||(!last&&(c<0||d<0))||(c==-2&&d!=-2))return (size_t)-1;
  if(o>=cap)return (size_t)-1;out[o++]=(unsigned char)((a<<2)|(b>>4));
  if(c>=0){if(o>=cap)return (size_t)-1;out[o++]=(unsigned char)((b<<4)|(c>>2));}
  if(d>=0){if(o>=cap)return (size_t)-1;out[o++]=(unsigned char)((c<<6)|d);}
  if(c==-2&&(b&15))return (size_t)-1;
  if(d==-2&&c>=0&&(c&3))return (size_t)-1;
 }
 return o;
}
