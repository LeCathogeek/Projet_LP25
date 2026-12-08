#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>

#include "server.h"
#include "network.h"
#include "transfer.h"

#define DEFAULT_PORT "2121"

static void print_usage(const char *program)
{
    printf("Usage : %s [options]\n", program);
    printf("  -h, --help          Affiche cette aide\n");
    printf("  -P, --port PORT     Port d'écoute (défaut : %s)\n", DEFAULT_PORT);
    printf("  -p, --password MDp  Mot de passe exigé\n");
    printf("  -r, --root DOSSIER  Répertoire racine servi\n");
    printf("  -m, --multi         Autorise plusieurs clients simultanés\n");
}

int main(int argc, char **argv)
{
    static const struct option long_options[] = {
        {"help",     no_argument,       NULL, 'h'},
        {"port",     required_argument, NULL, 'P'},
        {"password", required_argument, NULL, 'p'},
        {"root",     required_argument, NULL, 'r'},
        {"multi",    no_argument,       NULL, 'm'},
        {NULL,       0,                 NULL, 0}
    };
    const char *port = DEFAULT_PORT;
    const char *password = NULL;
    const char *root = ".";
    int multi = 0;
    int opt;

    while ((opt = getopt_long(argc, argv, ":hP:p:r:m",
                              long_options, NULL)) != -1) {
        switch (opt) {
        case 'h':
            print_usage(argv[0]);
            return 0;

        case 'P':
            port = optarg;
            break;

        case 'p':
            password = optarg;
            break;

        case 'r':
            root = optarg;
            break;

        case 'm':
            multi = 1;
            break;

        case ':':
            fprintf(stderr, "Erreur : l'option -%c attend un argument.\n",
                    optopt);
            print_usage(argv[0]);
            return 1;

        case '?':
        default:
            fprintf(stderr, "Erreur : option inconnue -%c.\n", optopt);
            print_usage(argv[0]);
            return 1;
        }
    }
    if (optind < argc) {
        fprintf(stderr, "Argument inattendu : %s\n", argv[optind]);
        return 1;
    }
    if (password == NULL) {
        fprintf(stderr, "Erreur : vous devez spécifier --password.\n");
        return 1;
    }
    if (server_init(root, password, port, multi) != 0) {
        fprintf(stderr, "Impossible d'initialiser le serveur.\n");
        return 1;
    }
    printf("Serveur démarré sur le port %s\n", port);
    printf("Répertoire racine : %s\n", root);
    return 0;
}
