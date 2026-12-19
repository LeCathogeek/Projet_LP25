#include "transfer.h"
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

#define BUFFER_TAILLE 4096

int write_all(int fd, const void *block, int len);
int envoie_block(int sock_fd, const void *buffer, uint32_t taille);
int envoye_fichier(int sock_fd, int file_fd, int mode_compresse);
int envoyer_dossier(int sock_fd, const void *dir_path, int mode_compresse);
int supprimer_dossier(const void *dir_path);

int transfert(transfer_mode mode,action_compress action,const char *source_path, int sock_fd){
	if(source_path == NULL){
		fprintf(stderr,"[erreur] chemin source NULL.\n");
		return -1;
	}
	if(sock_fd<0){
		fprintf(stderr,"[erreur] sock_fd negative\n");
		return -1;
	}
	struct stat st;
	if(stat((const char *)source_path, &st)<0){
		fprintf(stderr,"[erreur] stat sur source_path\n");
		return -1;
	}


	if(mode == TRANSFER_MODE_BRUTE || mode == TRANSFER_MODE_TELECHARGER || mode == TRANSFER_MODE_COMPRESSER){
		if(S_ISREG(st.st_mode)){
			int file_fd = open(source_path, O_RDONLY);
			if(file_fd < 0){
				fprintf(stderr,"[erreur] ouverture fichier source\n");
				return -1;
			}
			if(mode == TRANSFER_MODE_COMPRESSER){
				if(envoye_fichier(sock_fd,file_fd,1)<0){
					fprintf(stderr,"[erreur] envoye fichier\n");
					close(file_fd);
					return -1;
				}
			} else {
				if(envoye_fichier(sock_fd,file_fd,0)<0){
					fprintf(stderr,"[erreur] envoye fichier\n");
					close(file_fd);
					return -1;
				}
			}
			close(file_fd);
		} else if (S_ISDIR(st.st_mode)){
			if(mode == TRANSFER_MODE_COMPRESS){
				if(envoyer_dossier(sock_fd,source_path,1)<0){
					return -1;
				}
			} else {
				if(envoyer_dossier(sock_fd,source_path,0)<0){
					return -1;
				}
			}
	} else if (mode == TRANSFER_MODE_SUPPRIMER) {
		if(S_ISREG(st.st_mode)){
			if(unlink(source_path)<0){
				return -1;
			}
		} else if (S_ISDIR(st.st_mode)){
			if(supprimer_dossier(source_path)<0){
				return -1;
			}
		}
	} else {
		fprintf(stderr,"[erreur] mode de transfert inconnu.\n");
		return -1;
	}

	return 0;
}


int write_all(int fd, const void *block, int len) {
    if (len < 0 || (len > 0 && block == NULL)) {
        return -1;
    }

    if (len == 0) {
        return 0;
    }

    if (send_all(fd, block, len) < 0) {
        return -1;
    }

    return 1;
}

int envoie_block(int sock_fd, const void *buffer, uint32_t taille) {
	uint32_t net_taille = htonl(taille); // convertie 32 bit en ordre résuea (big-endian) pour l'envoie
	if(write_all(sock_fd,&net_taille,sizeof(net_taille))<0){
		return -1;
	}
	if (write_all(sock_fd, buffer, taille) < 0) {
		return -1;
	}
	return 0;
}

int envoye_fichier(int sock_fd, int file_fd, int mode_compresse) { //sock_fd le lien de la connexion réseau, file_fd liens avec le fichier sur le disk dure
	uint8_t buf[BUFFER_TAILLE];
	uint8_t comp_buff[8192]; // a adapter selon la fonction de compression
	unsigned long taille_comp = sizeof(comp_buff);
	while(1) {
		ssize_t n = read(file_fd,buf,sizeof(buf));
		if(n<0) {
			if(errno == EINTR) {
				continue; // interrompu par un signal
			}
			return -1;
		}
		if(n==0){ // fin du fichier
			break;
		}
		if(mode_compresse == 1){
			if (bloc_zlib(COMPRESS, buf,(unsigned long)n, compt_buff,&taille_comp) !=0){
				return -1;
			}
			if(envoie_block(sock_fd,comp_buff,(uint32_t)taille_comp)<0){
				return -1;
			}
		} else {
			if(envoie_block(sock_fd,buf,(uint32_t)n)<0){
				return -1;
			}
		}
	}

	if (envoie_block(sock_fd, NULL,0) < 0) { // 0 pour dire au serveur/client que le fichier est terminer
		return -1;
	}
	return 0;
}

int envoyer_dossier(int sock_fd, const void *dir_path, int mode_compresse){
	const char *path = (const char *)dir_path;
	if(!path){
		return -1;
	}
	DIR *dir = opendir(path);
	if(!dir){
		return -1;
	}
	struct dirent *entry;
	while((entry = readdir(dir))!=NULL) {
		if((strcmp(entry->d_name,".") == 0) || (strcmp(entry->d_name,"..") == 0)){ //verifie si ce sont les meme nom)
			continue;
		}
		size_t len = strlen(path) + strlen(entry->d_name) +2;
		char *chemin = malloc(len);
		snprintf(chemin,len,"%s/%s", path, entry->d_name);
		struct stat st;
		if(stat(chemin,&st)<0){
			continue;
		}
		if(S_ISREG(st.st_mode)){
			int fd = open(chemin, O_RDONLY);
			if(fd>=0){
				if(mode_compresse == 1){
					envoye_fichier(sock_fd,fd,1);
				} else {
					envoye_fichier(sock_fd,fd,0);
				}
				close(fd);
			}
		} else if(S_ISDIR(st.st_mode)){
			envoyer_dossier(sock_fd, chemin,mode_compresse);
		}
		free(chemin);
	}
	closedir(dir);
	return 0;
}

int supprimer_dossier(const void *dir_path) {
	const char *path = (const char *)dir_path;
	if(!path){
		return -1;
	}
	DIR *dir = opendir(path);
	if(!dir){
		return -1;
	}
	struct dirent *entry;
	while((entry = readdir(dir))!=NULL) {
		if((strcmp(entry->d_name,".") == 0) || (strcmp(entry->d_name,"..") == 0)){ //verifie si ce sont les meme nom)
			continue;
		}
		size_t len = strlen(path) + strlen(entry->d_name) +2;
		char *chemin = malloc(len);
		snprintf(chemin,len,"%s/%s", path, entry->d_name);
		struct stat st;
		if(stat(chemin,&st)==0){
			if(S_ISREG(st.st_mode)){
				if(unlink(chemin)<0){
					fprintf(stderr,"[erreur] supression fichier %s\n", chemin);
					free(chemin);
					closedir(dir);
					return -1;
				}
			} else if (S_ISDIR(st.st_mode)){
				if (supprimer_dossier(chemin)<0){
					free(chemin);
					closedir(dir);
					return -1;
				}
			}
		}
		free(chemin);
	}
	closedir(dir);
	if(rmdir(path)<0){
		fprintf(stderr,"[erreur×] suppression dossier %s\n", path);
		return -1;
	}
	return 0;
}
}