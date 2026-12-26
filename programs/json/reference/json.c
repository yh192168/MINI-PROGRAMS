#include "json.h"
#include <ctype.h>
typedef struct {const char *s;size_t n,p;unsigned depth;} Parser;
static void ws(Parser *p){while(p->p<p->n&&(p->s[p->p]==' '||p->s[p->p]=='\t'||p->s[p->p]=='\r'||p->s[p->p]=='\n'))p->p++;}
static int hex(int c){return (c>='0'&&c<='9')||(c>='a'&&c<='f')||(c>='A'&&c<='F');}
static int string(Parser *p){
 if(p->p>=p->n||p->s[p->p++]!='"')return 0;
 while(p->p<p->n){
  unsigned char c=(unsigned char)p->s[p->p++];
  if(c=='"')return 1;
  if(c<0x20)return 0;
  if(c=='\\'){
   if(p->p>=p->n)return 0;
   c=(unsigned char)p->s[p->p++];
   if(c=='u'){
    int k;for(k=0;k<4;k++){if(p->p>=p->n||!hex((unsigned char)p->s[p->p++]))return 0;}
   }else if(c!='"'&&c!='\\'&&c!='/'&&c!='b'&&c!='f'&&c!='n'&&c!='r'&&c!='t')return 0;
  }
 }
 return 0;
}
static int number(Parser *p){
 size_t i=p->p;
 if(i<p->n&&p->s[i]=='-')i++;
 if(i>=p->n)return 0;
 if(p->s[i]=='0')i++;
 else if(p->s[i]>='1'&&p->s[i]<='9'){do{i++;}while(i<p->n&&p->s[i]>='0'&&p->s[i]<='9');}
 else return 0;
 if(i<p->n&&p->s[i]=='.'){i++;if(i>=p->n||p->s[i]<'0'||p->s[i]>'9')return 0;do{i++;}while(i<p->n&&p->s[i]>='0'&&p->s[i]<='9');}
 if(i<p->n&&(p->s[i]=='e'||p->s[i]=='E')){
  i++;if(i<p->n&&(p->s[i]=='+'||p->s[i]=='-'))i++;
  if(i>=p->n||p->s[i]<'0'||p->s[i]>'9')return 0;
  do{i++;}while(i<p->n&&p->s[i]>='0'&&p->s[i]<='9');
 }
 p->p=i;return 1;
}
static int value(Parser *p);
static int array(Parser *p){
 if(++p->depth>32)return 0;p->p++;ws(p);
 if(p->p<p->n&&p->s[p->p]==']'){p->p++;p->depth--;return 1;}
 for(;;){if(!value(p))return 0;ws(p);if(p->p>=p->n)return 0;
  if(p->s[p->p]==']'){p->p++;p->depth--;return 1;}
  if(p->s[p->p++]!=',')return 0;ws(p);
 }
}
static int object(Parser *p){
 if(++p->depth>32)return 0;p->p++;ws(p);
 if(p->p<p->n&&p->s[p->p]=='}'){p->p++;p->depth--;return 1;}
 for(;;){if(!string(p))return 0;ws(p);if(p->p>=p->n||p->s[p->p++]!=':')return 0;
  ws(p);if(!value(p))return 0;ws(p);if(p->p>=p->n)return 0;
  if(p->s[p->p]=='}'){p->p++;p->depth--;return 1;}
  if(p->s[p->p++]!=',')return 0;ws(p);
 }
}
static int value(Parser *p){
 ws(p);if(p->p>=p->n)return 0;
 switch(p->s[p->p]){
 case '"':return string(p);
 case '[':return array(p);
 case '{':return object(p);
 case 't':if(p->n-p->p<4||p->s[p->p]!='t'||p->s[p->p+1]!='r'||p->s[p->p+2]!='u'||p->s[p->p+3]!='e')return 0;p->p+=4;return 1;
 case 'f':if(p->n-p->p<5||p->s[p->p]!='f'||p->s[p->p+1]!='a'||p->s[p->p+2]!='l'||p->s[p->p+3]!='s'||p->s[p->p+4]!='e')return 0;p->p+=5;return 1;
 case 'n':if(p->n-p->p<4||p->s[p->p]!='n'||p->s[p->p+1]!='u'||p->s[p->p+2]!='l'||p->s[p->p+3]!='l')return 0;p->p+=4;return 1;
 default:return number(p);
 }
}
int json_valid(const char *s,size_t n){
 Parser p={s,n,0,0};if(!s)return 0;
 if(!value(&p))return 0;ws(&p);return p.p==p.n;
}
