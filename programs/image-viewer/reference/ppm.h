#ifndef MINI_PPM_H
#define MINI_PPM_H
#include <stddef.h>
#include <stdio.h>
typedef struct { unsigned width,height; unsigned char *rgb; } PpmImage;
int ppm_load(FILE *file,PpmImage *image);
void ppm_free(PpmImage *image);
#endif
