#include "compress.h"
#include <stddef.h> //pour verifié si les pointeurs sont pas NULL
#include <zlib.h>
 
int bloc_zlib(compress_action action, const unsigned char *bloc_entre, unsigned long long_entre, unsigned char *bloc_sortie, unsigned long *long_sortie){
	int status;
	if(bloc_entre == NULL || bloc_sortie == NULL || long_sortie == NULL){
		return -1; // on verifie si les pointeur de sont pas null mais contient bien l'adress
	}
	if(action == COMPRESS){
		status = compress(bloc_sortie, long_sortie, bloc_entre, long_entre);
	} else if (action == DECOMPRESS){
		status = uncompress(bloc_sortie, long_sortie, bloc_entre, long_entre);
	} else {
		return -1;
	}
	if(status != Z_OK){
		return -1;
	}
	return 0;
}