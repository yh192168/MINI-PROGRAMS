#include "chat.h"
static int lower(int c){return c>='A'&&c<='Z'?c+32:c;}
static int contains(const char *s,const char *p) {
    int i,j;
    if(!s||!p) return 0;
    for(i=0;s[i];i++) {
        for(j=0;p[j]&&s[i+j]&&lower((unsigned char)s[i+j])==p[j];j++) {}
        if(!p[j]) return 1;
    }
    return 0;
}
const char *chat_reply(const char *s) {
    if(contains(s,"hello")||contains(s,"hi ")||contains(s," hi")||!strcmp(s,"hi")) return "Hello.";
    if(contains(s,"help")) return "Try: hello, name, help.";
    if(contains(s,"name")) return "I am MINI.";
    return "I do not know yet.";
}
