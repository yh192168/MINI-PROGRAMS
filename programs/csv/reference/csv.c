#include "csv.h"
int csv_parse_record(const char *in,size_t n,char *out,size_t cap,size_t *fields,size_t *used){
 size_t i=0,o=0,count=0;
 if(!in||!out||!fields||!used)return 0;
 for(;;){
  int quoted=0,closed=0;
  if(i<n&&in[i]=='"'){
   quoted=1;i++;
   while(i<n){
    char c=in[i++];
    if(c=='"'){
     if(i<n&&in[i]=='"'){i++;c='"';}
     else {closed=1;break;}
    }
    if(c=='\r'||c=='\n'||c==0)return 0;
    if(o+1>=cap)return 0;out[o++]=c;
   }
   if(!closed)return 0;
   if(i<n&&in[i]!=',')return 0;
  }else{
   while(i<n&&in[i]!=','){
    char c=in[i++];
    if(c=='"'||c=='\r'||c=='\n'||c==0)return 0;
    if(o+1>=cap)return 0;out[o++]=c;
   }
  }
  (void)quoted;
  if(o+1>=cap)return 0;out[o++]=0;count++;
  if(i>=n)break;
  if(in[i]!=',')return 0;
  i++;
  if(i==n){if(o+1>=cap)return 0;out[o++]=0;count++;break;}
 }
 *fields=count;*used=o;return 1;
}
