#include "life.h"
#include <string.h>
void life_step(unsigned char b[LIFE_H][LIFE_W]) {
    unsigned char n[LIFE_H][LIFE_W];
    int y,x,dy,dx;
    memset(n,0,sizeof n);
    for(y=0;y<LIFE_H;y++) for(x=0;x<LIFE_W;x++) {
        int sum=0;
        for(dy=-1;dy<=1;dy++) for(dx=-1;dx<=1;dx++) {
            int yy=y+dy,xx=x+dx;
            if((dx||dy)&&yy>=0&&yy<LIFE_H&&xx>=0&&xx<LIFE_W) sum+=!!b[yy][xx];
        }
        n[y][x]=(unsigned char)(sum==3 || (b[y][x] && sum==2));
    }
    memcpy(b,n,sizeof n);
}
