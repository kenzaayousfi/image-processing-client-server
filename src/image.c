#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#include "image.h"


image_t *image_load(const char *path) {
  image_t *img = malloc(sizeof(*img));
  if (!img) {
    return NULL;
  }
  img->data = stbi_load(path, &img->width, &img->height,
      &img->channels, 3);
  if (!img->data) {
    free(img);
    return NULL;
  }
  img->channels = 3;
  return img;
}

static void write_callback(void *context, void *data, int size) {
  fwrite(data, 1, size, (FILE *) context);
}

int image_save_stream(FILE *f, image_t *img, const char *format) {
  if (!f || !img || !img->data || !format) {
    return -1;
  }
  int ok = 0;
  if (strcmp(format, "png") == 0) {
    ok = stbi_write_png_to_func(
        write_callback, f,
        img->width, img->height, 3,
        img->data, img->width * 3
        );
  } else if (strcmp(format, "jpg") == 0 || strcmp(format, "jpeg") == 0) {
    ok = stbi_write_jpg_to_func(
        write_callback, f,
        img->width, img->height, 3,
        img->data, 90
        );
  } else if (strcmp(format, "bmp") == 0) {
    ok = stbi_write_bmp_to_func(
        write_callback, f,
        img->width, img->height, 3,
        img->data
        );
  }
  if (ok) {
    return 0;
  } else {
    return -1;
  }
}

void image_free(image_t *img) {
  if (!img) {
    return;
  }
  stbi_image_free(img->data);
  free(img);
}
