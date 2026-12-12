#ifndef TRANSFER_H
#define TRANSFER_H

#include <unistd.h>
#include <errno.h>

typedef enum{
	TRANSFER_MODE_BRUTE = 0,
	TRANSFER_MODE_COMPRESSER = 1,
	TRANSFER_MODE_TELECHARGER = 2,
	TRANSFER_MODE_SUPPRIMER = 3,
} transfer_mode;

int transfert(transfer_mode mode,const char *source_path);

#endif
