#include "common.h"

/* ===== Filtres ===== */

/* Filtre niveau de gris */
void *thread_grayscale(void *arg) {
  thread_arg_t *a = (thread_arg_t *) arg;
  image_t *img = a->img;
  for (int y = a->start_row; y < a->end_row; y++) {
    for (int x = 0; x < img->width; x++) {
      int idx = (y * img->width + x) * 3;
      unsigned char r = img->data[idx];
      unsigned char g = img->data[idx + 1];
      unsigned char b = img->data[idx + 2];
      unsigned char gray = (unsigned char) (
        0.299 * r + 0.587 * g + 0.114 * b
        );
      img->data[idx]
        = img->data[idx + 1]
          = img->data[idx + 2] = gray;
    }
  }
  return NULL;
}

/* Filtre négatif */
void *thread_negative(void *arg) {
  thread_arg_t *a = (thread_arg_t *) arg;
  image_t *img = a->img;
  for (int y = a->start_row; y < a->end_row; y++) {
    for (int x = 0; x < img->width; x++) {
      int idx = (y * img->width + x) * 3;
      img->data[idx] = 255 - img->data[idx];
      img->data[idx + 1] = 255 - img->data[idx + 1];
      img->data[idx + 2] = 255 - img->data[idx + 2];
    }
  }
  return NULL;
}

/* Filtre luminosité */
void *thread_brightness(void *arg) {
  thread_arg_t *a = (thread_arg_t *) arg;
  image_t *img = a->img;
  int delta = a->brightness;
  for (int y = a->start_row; y < a->end_row; y++) {
    for (int x = 0; x < img->width; x++) {
      int idx = (y * img->width + x) * 3;
      for (int c = 0; c < 3; c++) {
        int v = img->data[idx + c] + delta;
        if (v < 0) {
          v = 0;
        }
        if (v > 255) {
          v = 255;
        }
        img->data[idx + c] = (unsigned char) v;
      }
    }
  }
  return NULL;
}

/* ===== Worker ===== */

void worker_process(filter_request_t *req) {
  image_t *img = image_load(req->chemin);
  if (!img) {
    perror("image_load");
    _exit(EXIT_FAILURE);
  }

  const int NTHREADS = 4;
  pthread_t threads[NTHREADS];
  thread_arg_t args[NTHREADS];
  int rows_per_thread = img->height / NTHREADS;

  void *(*thread_func)(void *);
  switch (req->filtre) {
    case 1:
      thread_func = thread_negative;
      break;
    case 2:
      thread_func = thread_brightness;
      break;
    default:
      thread_func = thread_grayscale;
      break;
  }

  for (int i = 0; i < NTHREADS; i++) {
    args[i].img = img;
    args[i].start_row = i * rows_per_thread;
    args[i].end_row = (i == NTHREADS - 1)
        ? img->height
        : (i + 1) * rows_per_thread;
    args[i].brightness = req->parametres[0];
    if (pthread_create(&threads[i], NULL, thread_func, &args[i]) != 0) {
      perror("pthread_create");
      image_free(img);
      _exit(EXIT_FAILURE);
    }
  }
  // synchronisation
  for (int i = 0; i < NTHREADS; i++) {
    if (pthread_join(threads[i], NULL) != 0) {
      perror("pthread_join");
      image_free(img);
      _exit(EXIT_FAILURE);
    }
  }
  // envoie au client 
  char fifo_path[256];
  snprintf(fifo_path, sizeof(fifo_path),
      FIFO_TEMPLATE, req->pid);
  int fd = open(fifo_path, O_WRONLY);
  if (fd < 0) {
    perror("open fifo");
    image_free(img);
    _exit(EXIT_FAILURE);
  }
  FILE *f = fdopen(fd, "wb");
  if (!f) {
    perror("fdopen");
    close(fd);
    image_free(img);
    _exit(EXIT_FAILURE);
  }
  if (image_save_stream(f, img, req->format) != 0) {
    perror("image_save_stream");
    fclose(f);
    image_free(img);
    _exit(EXIT_FAILURE);
  }
  fclose(f);
  image_free(img);
}
