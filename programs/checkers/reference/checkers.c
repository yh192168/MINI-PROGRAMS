#include "checkers.h"
#include <stdlib.h>
int checkers_move(uint8_t b[8][8],int x1,int y1,int x2,int y2){
 int dx=x2-x1,dy=y2-y1,side,king,forward;
 uint8_t p;
 if(!b||x1<0||x1>=8||x2<0||x2>=8||y1<0||y1>=8||y2<0||y2>=8)return 0;
 p=b[y1][x1];if(!p||b[y2][x2]||((x1+y1)&1)==0||((x2+y2)&1)==0)return 0;
 side=(p==1||p==3)?1:-1;king=(p>=3);forward=side;
 if(abs(dx)!=abs(dy))return 0;
 if(abs(dx)==1&&(king||dy==forward)){
  b[y2][x2]=p;b[y1][x1]=0;return 1;
 }
 if(abs(dx)==2){
  uint8_t mid=b[y1+dy/2][x1+dx/2];
  if(!mid||((mid==1||mid==3)?1:-1)==side)return 0;
  b[y2][x2]=p;b[y1][x1]=0;b[y1+dy/2][x1+dx/2]=0;return 2;
 }
 return 0;
}
