
#define _POSIX_C_SOURCE 200809L

#include "../include/network.h"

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

/* Envoi complet des données. */
int send_all(int fd, const void *buffer, size_t size) {
    const char *data = buffer;
    size_t total = 0;
    ssize_t sent;

    while (total < size) {
        sent = send(fd, data + total,
                    size - total, MSG_NOSIGNAL);

        if (sent == -1 && errno == EINTR) {
            continue;
        }

        if (sent <= 0) {
            return -1;
        }

        total += sent;
    }

    return 0;
}

/* Réception complète des données. */
int recv_all(int fd, void *buffer, size_t size) {
    char *data = buffer;
    size_t total = 0;
    ssize_t received;

    while (total < size) {
        received = recv(fd, data + total,
                        size - total, 0);

        if (received == -1 && errno == EINTR) {
            continue;
        }

        if (received <= 0) {
            return -1;
        }

        total += received;
    }

    return 0;
}

/* Réception d'une ligne de texte. */
ssize_t recv_line(int fd, char *buffer, size_t size) {
    size_t total = 0;
    ssize_t received;
    char c;

    if (buffer == NULL || size < 2) {
        errno = EINVAL;
        return -1;
    }

    buffer[0] = '\0';

    while (1) {
        received = recv(fd, &c, 1, 0);

        if (received == -1 && errno == EINTR) {
            continue;
        }

        if (received == -1) {
            return -1;
        }

        if (received == 0) {
            if (total == 0) {
                return 0;
            }

            return -1;
        }

        if (total >= size - 1) {
            errno = EMSGSIZE;
            return -1;
        }

        buffer[total] = c;
        total++;
        buffer[total] = '\0';

        if (c == '\n') {
            return total;
        }
    }
}

/* Fermeture de la socket. */
int net_close(int fd) {
    return close(fd);
}