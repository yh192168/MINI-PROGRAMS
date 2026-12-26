#include "bf.h"
#include <stdlib.h>
#include <string.h>
int bf_run(const char *c,size_t n,unsigned char *t,size_t tn,
           const unsigned char *in,size_t il,unsigned char *out,
           size_t oc,size_t *ol,unsigned long budget) {
    size_t *jump, *stack,sp=0,ip=0,dp=0,ii=0,oo=0;unsigned long steps=0;
    if(!c||!t||!tn||(!in&&il)||!out||!ol)return 0;
    *ol=0;memset(t,0,tn);
    jump=(size_t*)malloc((n?n:1)*sizeof *jump);stack=(size_t*)malloc((n?n:1)*sizeof *stack);
    if(!jump||!stack){free(jump);free(stack);return 0;}
    for(ip=0;ip<n;ip++){
        jump[ip]=n;
        if(c[ip]=='[')stack[sp++]=ip;
        else if(c[ip]==']'){
            size_t open;if(!sp)goto fail;open=stack[--sp];jump[open]=ip;jump[ip]=open;
        }
    }
    if(sp)goto fail;
    ip=0;
    while(ip<n){
        if(++steps>budget)goto fail;
        switch(c[ip]){
        case '>':if(++dp>=tn)goto fail;break;
        case '<':if(!dp)goto fail;--dp;break;
        case '+':++t[dp];break;
        case '-':--t[dp];break;
        case '.':if(oo>=oc)goto fail;out[oo++]=t[dp];break;
        case ',':if(ii>=il)goto fail;t[dp]=in[ii++];break;
        case '[':if(!t[dp])ip=jump[ip];break;
        case ']':if(t[dp])ip=jump[ip];break;
        default:break;
        }
        ++ip;
    }
    *ol=oo;free(jump);free(stack);return 1;
fail:
    free(jump);free(stack);return 0;
}
