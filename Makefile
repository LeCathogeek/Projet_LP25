COMMON_SOURCES = src/network.c  src/compress.c src/transfer.c
CLIENT_SOURCES = src/main_client.c src/client.c src/ui.c src/anim.c
SERVER_SOURCES = src/main_server.c src/server.c

# Fichiers objets
COMMON_OBJECTS = $(COMMON_SOURCES:src/%.c=bin/%.o)
CLIENT_OBJECTS = $(CLIENT_SOURCES:src/%.c=bin/%.o)
SERVER_OBJECTS = $(SERVER_SOURCES:src/%.c=bin/%.o)

# Compilation des deux programmes
all: bin/ftp_client bin/ftp_server

# Création des dossiers
bin:
	mkdir -p $@

# Compilation des fichiers .c en .o
bin/%.o: src/%.c | bin
	gcc -Wall -Wextra -Iinclude -MMD -MP -c $< -o $@

# Compilation du client
bin/ftp_client: $(CLIENT_OBJECTS) $(COMMON_OBJECTS) | bin
	gcc -o $@ $^ -lncurses -lz

# Compilation du serveur
bin/ftp_server: $(SERVER_OBJECTS) $(COMMON_OBJECTS) | bin
	gcc -o $@ $^ -lz

# Nettoyage
clean:
	rm -rf bin/*.o
    rm -rf bin/*.d

# Dépendances des fichiers .h
-include $(COMMON_OBJECTS:.o=.d)
-include $(CLIENT_OBJECTS:.o=.d)
-include $(SERVER_OBJECTS:.o=.d)

.PHONY: all clean
