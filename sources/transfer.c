#include "transfer.h"
#include <stdio.h>

int transfert(transfer_mode mode,const char *source_path){
	if(source_path == NULL){
		printf("[erreur] chemin source NULL.\n");
		return -1;
	}
	if(mode == TRANSFER_MODE_BRUTE){

	} else if (mode == TRANSFER_MODE_COMPRESSER) {

	} else if (mode == TRANSFER_MODE_TELECHARGER) {

	} else if (mode == TRANSFER_MODE_SUPPRIMER) {

	} else {
		printf("[erreur] mode de transfert inconnu.\n");
		return -1;
	}

	return 0;
}

