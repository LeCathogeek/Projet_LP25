#ifndef LP25_NETWORK_H
#define LP25_NETWORK_H

#include <stdio.h>

/* Renvoie la socket connectée, ou -1 en cas d’erreur. */
int net_connect(const char *host, const char *port);

/* Crée une socket serveur et la met en écoute. */
int net_listen(const char *port);

/* Accepte la connexion d'un client. */
int net_accept(int server_fd);


#endif