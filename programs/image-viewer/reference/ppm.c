#include "ppm.h"
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

static int token(FILE *f,char *out,size_t cap) {
    int c;size_t n=0;
    do {
        c=fgetc(f);
        if(c=='#') { while(c!='\n'&&c!=EOF)c=fgetc(f); }
    } while(c!=EOF&&isspace((unsigned char)c));
    if(c==EOF) return 0;
    do {
        if(n+1>=cap) return 0;
        out[n++]=(char)c;c=fgetc(f);
    } while(c!=EOF&&!isspace((unsigned char)c)&&c!='#');
    if(c=='#') while(c!='\n'&&c!=EOF)c=fgetc(f);
    if(c=='\r') { int next=fgetc(f);if(next!='\n'&&next!=EOF)ungetc(next,f); }
    out[n]=0;
    return n!=0;
}
static int number(FILE *f,unsigned *v) {
    char b[32],*end;unsigned long n;
    if(!token(f,b,sizeof b)) return 0;
    if(!b[0]) return 0;
    n=strtoul(b,&end,10);
    if(*end||n>1000000ul) return 0;
    *v=(unsigned)n;return 1;
}
int ppm_load(FILE *f,PpmImage *im) {
    char magic[8];unsigned w,h,max;size_t bytes;
    if(!f||!im) return 0;
    im->width=im->height=0;im->rgb=NULL;
    if(!token(f,magic,sizeof magic)||strcmp(magic,"P6")) return 0;
    if(!number(f,&w)||!number(f,&h)||!number(f,&max)) return 0;
    if(!w||!h||w>320||h>200||max!=255) return 0;
    bytes=(size_t)w*h*3u;
    im->rgb=(unsigned char*)malloc(bytes);
    if(!im->rgb) return 0;
    if(fread(im->rgb,1,bytes,f)!=bytes) { free(im->rgb);im->rgb=NULL;return 0; }
    im->width=w;im->height=h;return 1;
}
void ppm_free(PpmImage *im) {
    if(im) { free(im->rgb);im->rgb=NULL;im->width=im->height=0; }
}
