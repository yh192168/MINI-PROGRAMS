#include "ppm.h"
#include <stdio.h>
int main(int argc,char **argv) {
    FILE *f;PpmImage im;unsigned x,y;
    if(argc!=2) { fprintf(stderr,"usage: ppm-viewer image.ppm\n");return 2; }
    f=fopen(argv[1],"rb");if(!f) { perror(argv[1]);return 2; }
    if(!ppm_load(f,&im)) { fclose(f);fputs("invalid P6 image\n",stderr);return 1; }
    fclose(f);
    for(y=0;y<im.height;y++) {
        for(x=0;x<im.width;x++) {
            unsigned char *p=im.rgb+((size_t)y*im.width+x)*3;
            printf("\033[48;2;%u;%u;%um  ",p[0],p[1],p[2]);
        }
        fputs("\033[0m\n",stdout);
    }
    ppm_free(&im);return 0;
}
