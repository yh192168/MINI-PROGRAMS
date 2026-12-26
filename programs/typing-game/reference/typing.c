#include "typing.h"
#include <stddef.h>
int typing_evaluate(const char *target,const char *typed,unsigned ms,TypingResult *out) {
    size_t a=0,b=0,i,limit;
    unsigned correct=0,total;
    if(!target||!typed||!out||!ms) return 0;
    while(target[a]) a++;
    while(typed[b]) b++;
    limit=a>b?a:b;
    for(i=0;i<limit;i++) if(i<a&&i<b&&target[i]==typed[i]) correct++;
    total=(unsigned)limit;
    out->correct=correct;out->total=total;
    out->accuracy_percent=total?(correct*100u/total):100u;
    out->wpm_milli=(unsigned)(((unsigned long)correct*12000000ul)/ms);
    return 1;
}
