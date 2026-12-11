
#define _POSIX_C_SOURCE 200809L

#include "network.h"
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/socket.h>
#include <netdb.h>

/* Connexion du client au serveur. */
int net_connect(const char *host, const char *port) {
    struct addrinfo hints;
    struct addrinfo *result;
    struct addrinfo *current;
    int fd = -1;

    if (host == NULL || port == NULL) {
        return -1;
    }

    memset(&hints, 0, sizeof(hints));

    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;

    if (getaddrinfo(host, port, &hints, &result) != 0) {
        return -1;
    }

    for (current = result; current != NULL;
         current = current->ai_next) {

        fd = socket(current->ai_family,
                    current->ai_socktype,
                    current->ai_protocol);

        if (fd == -1) {
            continue;
        }

        if (connect(fd, current->ai_addr,
                    current->ai_addrlen) == 0) {
            break;
        }

        close(fd);
        fd = -1;
    }

    freeaddrinfo(result);

    return fd;
}

/* Creation de la socket d'ecoute du serveur. */
int net_listen(const char *port) {
    struct addrinfo hints;
    struct addrinfo *result;
    struct addrinfo *current;
    int fd = -1;
    int option = 1;

    if (port == NULL) {
        return -1;
    }

    memset(&hints, 0, sizeof(hints));

    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;

    if (getaddrinfo(NULL, port, &hints, &result) != 0) {
        return -1;
    }

    for (current = result; current != NULL;
         current = current->ai_next) {

        fd = socket(current->ai_family,
                    current->ai_socktype,
                    current->ai_protocol);

        if (fd == -1) {
            continue;
        }

        if (setsockopt(fd, SOL_SOCKET, SO_REUSEADDR,
                       &option, sizeof(option)) == 0 &&
            bind(fd, current->ai_addr,
                 current->ai_addrlen) == 0 &&
            listen(fd, SOMAXCONN) == 0) {
            break;
        }

        close(fd);
        fd = -1;
    }

    freeaddrinfo(result);

    return fd;
}

/* Accepte une nouvelle connexion cliente. */
int net_accept(int server_fd) {
    int client_fd;

    do {
        client_fd = accept(server_fd, NULL, NULL);
    } while (client_fd == -1 && errno == EINTR);

    return client_fd;
}
