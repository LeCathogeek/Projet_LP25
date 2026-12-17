#define _XOPEN_SOURCE 700

#include "../include/server.h"
#include "../include/network.h"

#include <dirent.h>
#include <limits.h>
#include <signal.h>
#include <sys/stat.h>
#include <sys/wait.h>

#define BUFFER_SIZE 4096

static volatile sig_atomic_t server_fd = -1;
static volatile sig_atomic_t running = 1;

/** @brief Arrête le serveur lors d'un Ctrl+C. */
static void stop_server(int sig) {
    (void)sig;
    running = 0;

    if (server_fd >= 0) {
        net_close(server_fd);
        server_fd = -1;
    }
}

/** @brief Envoie une réponse au client. */
static int send_response(int fd, const char *message) {
    return send_all(fd, message, strlen(message));
}

/** @brief Vérifie que le chemin reste dans la racine du serveur. */
static int resolve_path(const char *root, const char *source, char *path) {
    char candidate[PATH_MAX];
    size_t n = strlen(root);

    int len = snprintf(candidate, sizeof(candidate), "%s%s",
                       source[0] == '/' ? root : "", source);

    if (len < 0 || (size_t)len >= sizeof(candidate) ||
        realpath(candidate, path) == NULL) {
        return -1;
    }

    if (strcmp(root, "/") == 0 ||
        (strncmp(path, root, n) == 0 &&
        (path[n] == '/' || path[n] == '\0'))) {
        return 0;
    }

    return -1;
}

/** @brief Crée un dossier après vérification de son parent. */
static int make_directory(const char *root, const char *source) {
    char copy[PATH_MAX], parent[PATH_MAX], target[PATH_MAX];

    if (!*source || strlen(source) >= sizeof(copy)) {
        return -1;
    }

    strcpy(copy, source);

    char *slash = strrchr(copy, '/');
    char *name = slash ? slash + 1 : copy;

    if (slash) {
        *slash = '\0';
    }

    if (!*name || !strcmp(name, ".") || !strcmp(name, "..")) {
        return -1;
    }

    if (resolve_path(root, slash ? (slash == copy ? "/" : copy) : ".",
                     parent) < 0) {
        return -1;
    }

    int len = snprintf(target, sizeof(target), "%s/%s", parent, name);

    if (len < 0 || (size_t)len >= sizeof(target)) {
        return -1;
    }

    return mkdir(target, 0755);
}

/** @brief Envoie la liste des fichiers et dossiers au client. */
static int list_directory(int fd, const char *path) {
    struct dirent **entries;
    char line[BUFFER_SIZE], full[PATH_MAX];
    int count = 0;
    int n = scandir(path, &entries, NULL, alphasort);

    if (n < 0) {
        return send_response(fd, "550 Access denied\n");
    }

    struct stat *info = calloc(n ? (size_t)n : 1, sizeof(*info));

    if (info == NULL) {
        for (int i = 0; i < n; i++) {
            free(entries[i]);
        }

        free(entries);
        return send_response(fd, "451 Local error\n");
    }

    // On compte les fichiers et dossiers valides.
    for (int i = 0; i < n; i++) {
        const char *name = entries[i]->d_name;

        if (!strcmp(name, ".") || !strcmp(name, "..") ||
            strpbrk(name, "\r\n")) {
            continue;
        }

        int len = snprintf(full, sizeof(full), "%s/%s", path, name);

        if (len < 0 || (size_t)len >= sizeof(full)) {
            continue;
        }

        if (lstat(full, &info[i]) == 0 &&
            (S_ISDIR(info[i].st_mode) || S_ISREG(info[i].st_mode))) {
            count++;
        } else {
            info[i].st_mode = 0;
        }
    }

    snprintf(line, sizeof(line), "150 %d\n", count);
    int result = send_response(fd, line);

    // On envoie chaque élément au client.
    for (int i = 0; i < n; i++) {
        if (result == 0 && info[i].st_mode != 0) {
            int dir = S_ISDIR(info[i].st_mode);

            snprintf(line, sizeof(line), "%c %lld %s\n",
                     dir ? 'D' : 'F',
                     dir ? 0LL : (long long)info[i].st_size,
                     entries[i]->d_name);

            result = send_response(fd, line);
        }

        free(entries[i]);
    }

    free(entries);
    free(info);

    return result < 0 ? -1 : send_response(fd, "226 Complete\n");
}

/** @brief Authentifie le client et traite ses commandes. */
static void handle_client(int fd, const ServerOptions *options,
                          const char *root) {
    char buffer[BUFFER_SIZE], path[PATH_MAX], response[PATH_MAX + 32];
    int authenticated = 0, attempts = 0;
    ssize_t n;

    if (chdir(root) < 0 ||
        send_response(fd, "220 LP25-FTP ready\n") < 0) {
        return;
    }

    while ((n = recv_line(fd, buffer, sizeof(buffer))) > 0) {
        const char *reply;

        if (memchr(buffer, '\0', (size_t)n)) {
            return;
        }

        // Séparation de la commande et de son argument.
        buffer[strcspn(buffer, "\r\n")] = '\0';
        char *arg = strchr(buffer, ' ');

        if (arg) {
            *arg++ = '\0';
        } else {
            arg = buffer + strlen(buffer);
        }

        fprintf(stderr, "Commande : %s\n", buffer);

        // Déconnexion.
        if (!strcmp(buffer, "QUIT")) {
            send_response(fd, "221 Goodbye\n");
            break;
        }

        // Authentification.
        else if (!strcmp(buffer, "AUTH")) {
            authenticated = !strcmp(arg, options->password);
            attempts = authenticated ? 0 : attempts + 1;

            reply = authenticated ? "230 Authentication successful\n"
                                  : "530 Authentication failed\n";
        }

        else if (!authenticated) {
            reply = "530 Authentication required\n";
        }

        // Dossier courant.
        else if (!strcmp(buffer, "PWD")) {
            if (resolve_path(root, ".", path) < 0) {
                reply = "550 Access denied\n";
            } else {
                const char *relative = !strcmp(root, "/") ?
                                       path : path + strlen(root);

                snprintf(response, sizeof(response), "257 %s\n",
                         *relative ? relative : "/");

                reply = response;
            }
        }

        // Changement de dossier.
        else if (!strcmp(buffer, "CWD")) {
            reply = *arg && resolve_path(root, arg, path) == 0 &&
                    chdir(path) == 0 ?
                    "250 OK\n" : "550 Access denied\n";
        }

        // Liste des fichiers et dossiers.
        else if (!strcmp(buffer, "LIST")) {
            if (resolve_path(root, *arg ? arg : ".", path) == 0) {
                if (list_directory(fd, path) < 0) {
                    break;
                }

                continue;
            }

            reply = "550 Access denied\n";
        }

        // Création d'un dossier.
        else if (!strcmp(buffer, "MKDIR")) {
            reply = make_directory(root, arg) == 0 ?
                    "250 OK\n" : "550 Access denied\n";
        }

        // Commandes à relier au module transfer.c.
        else if (!strcmp(buffer, "PUT") ||
                 !strcmp(buffer, "GET") ||
                 !strcmp(buffer, "DEL")) {
            reply = "502 Not implemented\n";
        }

        else {
            reply = "500 Unknown command\n";
        }

        if (send_response(fd, reply) < 0 || attempts >= 3) {
            break;
        }
    }
}

/** @brief Lance le serveur et accepte les connexions. */
int server_run(ServerOptions options) {
    char root[PATH_MAX];
    struct stat st;
    struct sigaction action = {0};

    // Vérification du dossier racine.
    if (!realpath(options.root, root) ||
        stat(root, &st) < 0 || !S_ISDIR(st.st_mode)) {
        fprintf(stderr, "Erreur : racine invalide.\n");
        return -1;
    }

    // Création de la socket d'écoute.
    server_fd = net_listen(options.port);

    if (server_fd < 0) {
        fprintf(stderr, "Erreur : création du serveur.\n");
        return -1;
    }

    // Gestion des signaux.
    action.sa_handler = stop_server;
    sigemptyset(&action.sa_mask);

    if (sigaction(SIGINT, &action, NULL) < 0) {
        net_close(server_fd);
        return -1;
    }

    if (options.multi) {
        signal(SIGCHLD, SIG_IGN);
    }

    fprintf(stderr, "Serveur en écoute sur le port %s\n", options.port);

    while (running) {
        int fd = net_accept(server_fd);

        if (fd < 0) {
            if (!running) {
                break;
            }

            perror("accept");
            net_close(server_fd);
            return -1;
        }

        if (!running) {
            net_close(fd);
            break;
        }

        // Création d'un processus pour le client.
        pid_t pid = fork();

        if (pid == 0) {
            signal(SIGINT, SIG_DFL);
            net_close(server_fd);

            handle_client(fd, &options, root);

            net_close(fd);
            _exit(0);
        }

        net_close(fd);

        if (pid < 0) {
            perror("fork");
        }

        // En mode simple, le père attend la fin du client.
        else if (!options.multi) {
            if (!running) {
                kill(pid, SIGINT);
            }

            while (waitpid(pid, NULL, 0) < 0 && errno == EINTR) {
                if (!running) {
                    kill(pid, SIGINT);
                }
            }
        }
    }

    return 0;
}