#include "../include/transfer.h"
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

int write_all(int fd, const void *block, int len){ //fd = descripteur de fichier (id renvoye par open pour identifier le fichier)
	if (len<0 || (len>0 && block == NULL)){ //verification si il y a bien quelque chose stocker dans block
		return -1;
	} else if (len == 0) {
		return 0;
	}
	int envoye = 0;
	const char *data = (const char *)block; //convertie block en char
	while (envoye < len){ //en cas ou si ça s'envoie pas tout d'un coup
		int n = write(fd, data + envoye, len - envoye); //data + envoye = adress de depart + ce qu'on a deja envoye
		if (n<=0){
			if(errno == EINTR){ //ça a ete interrompu, on fait continue pour retanter
				continue;
			}
			return -1;
		}
		envoye = envoye + n;
	}
	return 1; // -1 = une erreur (soit interrompu soit une argument mal mis), 0 = block vide, 1 = programme fini
}
