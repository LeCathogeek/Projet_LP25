#ifndef LP25_SERVER_H
#define LP25_SERVER_H

#include <stdio.h>
#include <getopt.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>

typedef struct {
    const char *port;
    const char *password;
    const char *root;
    int multi;
} ServerOptions;

/**
 * @brief Lance le serveur et traite les connexions.
 * @param options Paramètres du serveur.
 * @return 0 en cas de succès, -1 en cas d'erreur.
 */
int server_run(ServerOptions options);

#endif