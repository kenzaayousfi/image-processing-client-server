#include "common.h"

// mémoriser le chemin de la FIFO de réponse du client
static char fifo_path[256];

void handle_sigint(int sig) {
  (void)sig;
  unlink(fifo_path);
  _exit(EXIT_FAILURE);
}

int main(int argc, char *argv[]) {
  if (argc < 3) {
    fprintf(stderr,
      "Usage:\n"
      "  %s image.[bmp|png|jpg] gris\n"
      "  %s image.[bmp|png|jpg] negatif\n"
      "  %s image.[bmp|png|jpg] luminosite <valeur>\n",
      argv[0], argv[0], argv[0]);
    exit(EXIT_FAILURE);
  }

  // Création de la FIFO de réponse (dédiée au client)
  pid_t pid = getpid();

  snprintf(fifo_path, sizeof(fifo_path),
           FIFO_TEMPLATE, pid);

  if (mkfifo(fifo_path, 0666) == -1 && errno != EEXIST) {
    perror("mkfifo fifo_rep");
    exit(EXIT_FAILURE);
  }

  // Installation du signal handler
  struct sigaction sa;
  sa.sa_handler = handle_sigint;
  sigemptyset(&sa.sa_mask);
  sa.sa_flags = 0;
  sigaction(SIGINT, &sa, NULL);

  // Construction de la requête filter_request_t
  filter_request_t req;
  // initialiser la zone req à 0 
  memset(&req, 0, sizeof(req));

  req.pid = pid;

  // Copie du chemin image
  strncpy(req.chemin, argv[1], sizeof(req.chemin) - 1);
  req.chemin[sizeof(req.chemin) - 1] = '\0';

  // Déduire le format depuis l’extension
  char *ext = strrchr(req.chemin, '.');
  if (ext) {
    strncpy(req.format, ext + 1, sizeof(req.format) - 1);
    req.format[sizeof(req.format) - 1] = '\0';
  } else {
    strcpy(req.format, "bmp");
  }

  // Normalisation en minuscules
  for (char *p = req.format; *p; p++) {
    *p = tolower(*p);
  }

  // Choix du filtre
  if (strcmp(argv[2], "gris") == 0) {
    req.filtre = 0;
  } else if (strcmp(argv[2], "negatif") == 0) {
    req.filtre = 1;
  } else if (strcmp(argv[2], "luminosite") == 0) {
    if (argc < 4) {
      fprintf(stderr, "Erreur : valeur de luminosité manquante\n");
      unlink(fifo_path);
      exit(EXIT_FAILURE);
    }
    req.filtre = 2;
    req.parametres[0] = atoi(argv[3]);
  } else {
    fprintf(stderr, "Filtre inconnu : %s\n", argv[2]);
    unlink(fifo_path);
    exit(EXIT_FAILURE);
  }
      
  // Envoi de la requête au serveur (FIFO commune)
  int req_fd = open(REQ_FIFO, O_WRONLY);
  if (req_fd < 0) {
    perror("open REQ_FIFO");
    unlink(fifo_path);
    exit(EXIT_FAILURE);
  }

  if (write(req_fd, &req, sizeof(req)) != sizeof(req)) {
    perror("write req");
    close(req_fd);
    unlink(fifo_path);
    exit(EXIT_FAILURE);
  }

  close(req_fd);

  printf("Requête envoyée (filtre=%s, format=%s)\n",
         argv[2], req.format);

  // Attente du résultat (FIFO dédiée)
  int fd = open(fifo_path, O_RDONLY);
  if (fd < 0) {
    perror("open fifo_rep");
    unlink(fifo_path);
    exit(EXIT_FAILURE);
  }

  // Préparer le nom du fichier de sortie
  char output_name[256];
  snprintf(output_name, sizeof(output_name),
         "images_out/image_result_%d.%s", pid, req.format);


  // Ouvrir le fichier de sortie
  FILE *out = fopen(output_name, "wb");
  if (!out) {
    perror("fopen output");
    close(fd);
    unlink(fifo_path);
    exit(EXIT_FAILURE);
  }

  // Boucle de lecture/écriture (transfert binaire)
  char buffer[4096];
  ssize_t n;
  while ((n = read(fd, buffer, sizeof(buffer))) > 0) {
    if (fwrite(buffer, 1, n, out) != (size_t)n) {
      perror("fwrite");
      break;
    }
  }

  fclose(out);
  close(fd);

  if (unlink(fifo_path) == -1) {
    perror("unlink fifo_rep");
  }

  printf("Image reçue et sauvegardée dans %s\n", output_name);

  return EXIT_SUCCESS;
}
