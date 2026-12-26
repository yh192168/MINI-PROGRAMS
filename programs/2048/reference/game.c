#include "game.h"
static int line(Game2048 *g,int dir,int n) {
    uint32_t a[4]={0,0,0,0};int i,k=0,out=0;
    for(i=0;i<4;i++){
        int x=(dir==G2048_LEFT?i:dir==G2048_RIGHT?3-i:n);
        int y=(dir==G2048_UP?i:dir==G2048_DOWN?3-i:n);
        uint32_t v=(dir<2?g->cell[n][x]:g->cell[y][n]);
        if(v)a[k++]=v;
    }
    for(i=0;i+1<k;i++)if(a[i]&&a[i]==a[i+1]){
        a[i]*=2;g->score+=a[i];a[i+1]=0;i++;
    }
    {uint32_t b[4]={0,0,0,0};int j=0;for(i=0;i<k;i++)if(a[i])b[j++]=a[i];for(i=0;i<4;i++)if(a[i]!=b[i])out=1;
    for(i=0;i<4;i++){
        int x=(dir==G2048_LEFT?i:dir==G2048_RIGHT?3-i:n);
        int y=(dir==G2048_UP?i:dir==G2048_DOWN?3-i:n);
        if(dir<2)g->cell[n][x]=b[i];else g->cell[y][n]=b[i];
    }}
    return out;
}
int game2048_move(Game2048 *g,int dir){
    int n,changed=0;if(!g||dir<0||dir>3)return 0;
    for(n=0;n<4;n++)changed|=line(g,dir,n);
    return changed;
}
