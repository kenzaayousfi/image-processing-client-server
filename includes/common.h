#ifndef COMMON_H
#define COMMON_H

#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <pthread.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <signal.h>
#include <errno.h>
#include <ctype.h>

#include "image.h"

/* FIFO de requêtes client -> serveur */
#define REQ_FIFO "/tmp/fifo_req"

/* FIFO de réponse serveur/worker -> client */
#define FIFO_TEMPLATE "/tmp/fifo_rep_%d"

/* Requête envoyée par le client */
typedef struct {
  pid_t pid;          // PID du client
  char chemin[256];   // Chemin de l'image
  int filtre;         // Type de filtre
  int parametres[5];  // Paramètres optionnels (ex: luminosité)
  char format[8];     // Format de sortie ("bmp", "png", "jpg", "jpeg")
} filter_request_t;

/* Arguments passés à chaque thread du worker */
typedef struct {
  image_t *img;       // Image partagée entre threads (worker)
  int start_row;      // Première ligne à traiter
  int end_row;        // Dernière ligne (exclusive)
  int brightness;     // Paramètre luminosité
} thread_arg_t;

#endif
