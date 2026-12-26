#include "regex.h"
#include <stdlib.h>
#include <string.h>
typedef struct {unsigned char ch,any,star;} Atom;
int mini_regex_match(const char *pat,const char *txt){
 Atom a[256];size_t m=0,n,i,j,start=0;int anchored=0,endanch=0;
 unsigned char *dp;
 if(!pat||!txt)return 0;
 if(*pat=='^'){anchored=1;pat++;}
 n=strlen(pat);
 if(n&&pat[n-1]=='$'){endanch=1;n--;}
 for(i=0;i<n;){
  if(pat[i]=='*'||m>=256)return 0;
  a[m].any=(pat[i]=='.');a[m].ch=(unsigned char)pat[i++];a[m].star=0;
  if(i<n&&pat[i]=='*'){a[m].star=1;i++;}
  m++;
 }
 n=strlen(txt);if(n>4096)return 0;
 dp=(unsigned char*)calloc((m+1)*(n+1),1);if(!dp)return 0;
 #define D(I,J) dp[(I)*(n+1)+(J)]
 for(j=0;j<=n;j++)D(m,j)=(unsigned char)(endanch?j==n:1);
 for(i=m;i-->0;){
  for(j=n+1;j-->0;){
   int hit=j<n&&(a[i].any||a[i].ch==(unsigned char)txt[j]);
   if(a[i].star)D(i,j)=D(i+1,j)||(hit&&D(i,j+1));
   else D(i,j)=hit&&D(i+1,j+1);
  }
 }
 if(anchored)start=0;
 for(j=start;j<=n;j++)if(D(0,j)){free(dp);return 1;}
 free(dp);return 0;
 #undef D
}
