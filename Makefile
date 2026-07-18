# =========================
# Compilateur et options
# =========================
CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -pthread -Iincludes
LDFLAGS = -lm

# =========================
# Dossiers
# =========================
SRC_DIR   = src
BUILD_DIR = build
IMG_IN    = images_in
IMG_OUT   = images_out
MKDIR_P   = mkdir -p

# =========================
# Objets
# =========================
CLIENT_OBJ = $(BUILD_DIR)/client.o
SERVER_OBJ = $(BUILD_DIR)/server.o $(BUILD_DIR)/worker.o $(BUILD_DIR)/image.o

# =========================
# Exécutables
# =========================
CLIENT = client
SERVER = server

# =========================
# Règle par défaut
# =========================
all: dirs $(CLIENT) $(SERVER)

# =========================
# Création des dossiers
# =========================
dirs:
	$(MKDIR_P) $(BUILD_DIR)
	$(MKDIR_P) $(IMG_IN)
	$(MKDIR_P) $(IMG_OUT)

# =========================
# Client
# =========================
$(CLIENT): $(CLIENT_OBJ)
	$(CC) $^ -o $@ $(LDFLAGS)

# =========================
# Serveur
# =========================
$(SERVER): $(SERVER_OBJ)
	$(CC) $^ -o $@ $(LDFLAGS)

# =========================
# Compilation des .c en .o
# =========================
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	$(MKDIR_P) $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# =========================
# Nettoyage
# =========================
clean:
	$(RM) -r $(BUILD_DIR) $(CLIENT) $(SERVER)

.PHONY: all clean dirs
