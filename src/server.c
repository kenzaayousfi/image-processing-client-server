#include "common.h"

void worker_process(filter_request_t *req);

static volatile sig_atomic_t running = 1;

/* Arrêt propre */
void handle_sigint(int sig) {
  (void) sig;
  running = 0;
}

/* Nettoyage des workers afin d'éviter les zombies */
void handle_sigchld(int sig) {
  (void) sig;
  while (waitpid(-1, NULL, WNOHANG) > 0) {
  }
}

int main(void) {
  int req_fd = -1;
  int dummy_fd = -1;
  int error = 0;
  // Création de la fifo commune
  if (mkfifo(REQ_FIFO, 0666) == -1 && errno != EEXIST) {
    perror("mkfifo REQ_FIFO");
    error = 1;
  }
  printf("Serveur prêt (multi-clients). En attente de requêtes...\n");

  // Installation SIGINT
  struct sigaction sa_int;
  sa_int.sa_handler = handle_sigint;
  sigemptyset(&sa_int.sa_mask);
  sa_int.sa_flags = 0;
  if (!error && sigaction(SIGINT, &sa_int, NULL) == -1) {
    perror("sigaction SIGINT");
    error = 1;
  }

  // Installation SIGCHLD
  struct sigaction sa_chld;
  sa_chld.sa_handler = handle_sigchld;
  sigemptyset(&sa_chld.sa_mask);
  sa_chld.sa_flags = SA_RESTART | SA_NOCLDSTOP;
  if (!error && sigaction(SIGCHLD, &sa_chld, NULL) == -1) {
    perror("sigaction SIGCHLD");
    error = 1;
  }

  // OUvrir la fifo des requetes
  while (!error && (req_fd = open(REQ_FIFO, O_RDONLY)) == -1) {
    if (errno == EINTR && !running) {
      error = 1;
      break;
    }
    perror("open REQ_FIFO (read)");
  }
  while (!error && (dummy_fd = open(REQ_FIFO, O_WRONLY)) == -1) {
    if (errno == EINTR && !running) {
      error = 1;
      break;
    }
    perror("open REQ_FIFO (dummy)");
  }
  /* Boucle principale */
  while (!error && running) {
    filter_request_t req;
    ssize_t n = read(req_fd, &req, sizeof(req));
    if (n < 0) {
      if (errno == EINTR && !running) {
        break;
      }
      perror("read REQ_FIFO");
      continue;
    }
    if (n == 0) {
      continue;
    }
    printf("Requête reçue : PID=%d, image=%s, filtre=%d\n",
        req.pid, req.chemin, req.filtre);
    pid_t pid = fork();
    if (pid == -1) {
      perror("fork");
      continue;
    }
    if (pid == 0) {
      worker_process(&req);
      _exit(EXIT_SUCCESS);
    }
  }
  /* Nettoyage final */
  if (req_fd >= 0) {
    close(req_fd);
  }
  if (dummy_fd >= 0) {
    close(dummy_fd);
  }
  if (unlink(REQ_FIFO) == -1) {
    perror("unlink REQ_FIFO");
  }
  printf("\nServeur arrêté proprement.\n");
  return error ? EXIT_FAILURE : EXIT_SUCCESS;
}
