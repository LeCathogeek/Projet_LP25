#ifndef TRANSFER_H
#define TRANSFER_H

#include "network.h"
#include "compress.h"
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <unistd.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <dirent.h>
#include <arpa/inet.h>

typedef enum{
	TRANSFER_MODE_BRUTE = 0,
	TRANSFER_MODE_COMPRESSER = 1,
	TRANSFER_MODE_TELECHARGER = 2,
	TRANSFER_MODE_SUPPRIMER = 3,
} transfer_mode;

#define BUFFER_TAILLE 4096

int transfert(transfer_mode mode,const char *source_path, int sock_fd);

int write_all(int fd, const void *block, int len);

int envoie_block(int sock_fd, const void *buffer, uint32_t taille);

int envoye_fichier(int sock_fd, int file_fd, int mode_compresse);

int envoyer_dossier(int sock_fd, const void *dir_path, int mode_compresse);

int supprimer_dossier(const void *dir_path);
#endif