#include "forth.h"
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
int forth_run(const char *src,int *s,size_t cap,size_t *depth,int *out,size_t oc,size_t *on){
    const char *p=src;size_t d=0,n=0;
    if(!src||!s||!depth||!out||!on)return 0;
    while(*p){
        char token[32];size_t k=0;char *end;long v;
        while(*p==' '||*p=='\n'||*p=='\t')p++;
        if(!*p)break;
        while(*p&&*p!=' '&&*p!='\n'&&*p!='\t'){
            if(k+1>=sizeof token)return 0;token[k++]=*p++;
        }
        token[k]=0;errno=0;v=strtol(token,&end,10);
        if(*end==0&&k&&errno!=ERANGE&&v>=INT_MIN&&v<=INT_MAX){
            if(d>=cap)return 0;s[d++]=(int)v;
        } else if(!strcmp(token,"DUP")){
            if(!d||d>=cap)return 0;s[d]=s[d-1];d++;
        } else if(!strcmp(token,"DROP")){
            if(!d)return 0;d--;
        } else if(!strcmp(token,"SWAP")){
            int t;if(d<2)return 0;t=s[d-1];s[d-1]=s[d-2];s[d-2]=t;
        } else if(!strcmp(token,".")){
            if(!d||n>=oc)return 0;out[n++]=s[--d];
        } else {
            int a,b;long z;if(d<2)return 0;b=s[--d];a=s[--d];
            if(!strcmp(token,"+"))z=(long)a+b;
            else if(!strcmp(token,"-"))z=(long)a-b;
            else if(!strcmp(token,"*"))z=(long)a*b;
            else if(!strcmp(token,"/")){if(!b)return 0;z=a/b;}
            else return 0;
            if(z<INT_MIN||z>INT_MAX)return 0;s[d++]=(int)z;
        }
    }
    *depth=d;*on=n;return 1;
}
