#ifndef COMPRESS_H
#define COMPRESS_H

typedef enum{
	COMPRESS = 0,
	DECOMPRESS = 1
} compress_action;

int bloc_zlib(compress_action action, const unsigned char *bloc_entre, unsigned long long_entre, unsigned char *bloc_sortie, unsigned long *long_sortie); // unsigned long/unsigned char car la bilbiothèque zlib s'attend a recevoir ce type la

#endif