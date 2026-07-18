#ifndef IMAGE_H
#define IMAGE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  int width;             // longueur
  int height;            // hauteur
  int channels;          // nombre de canaux par pixels
  unsigned char *data;   // buffer contenant les pixels
} image_t;

image_t *image_load(const char *path);
int image_save_stream(FILE *f, image_t *img, const char *format);
void image_free(image_t *img);

#endif
