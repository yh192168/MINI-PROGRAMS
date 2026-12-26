#include "../reference/ppm.h"
#include <assert.h>
#include <stdio.h>
int main(void) {
    FILE *f=tmpfile();PpmImage im;
    const unsigned char header[]="P6\n# test image\n2 1\n255\n";
    const unsigned char pixels[]={255,0,0,0,255,0};
    assert(f);
    fwrite(header,1,sizeof(header)-1,f);fwrite(pixels,1,sizeof pixels,f);rewind(f);
    assert(ppm_load(f,&im));assert(im.width==2&&im.height==1);
    assert(im.rgb[0]==255&&im.rgb[4]==255);
    ppm_free(&im);fclose(f);
    puts("PPM viewer tests passed");return 0;
}
