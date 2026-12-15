#include "../include/server.h"

int main(int argc, char **argv) {
    ServerOptions options;

    options.port = "2121";
    options.password = NULL;
    options.root = ".";
    options.multi = 0;

    const struct option long_options[] = {
        {"help",     no_argument,       NULL, 'h'},
        {"port",     required_argument, NULL, 'P'},
        {"password", required_argument, NULL, 'p'},
        {"root",     required_argument, NULL, 'r'},
        {"multi",    no_argument,       NULL, 'm'},
        {NULL,       0,                 NULL,  0}
    };

    int opt;

    while ((opt = getopt_long(argc, argv, "hP:p:r:m",
                              long_options, NULL)) != -1) {
        switch (opt) {
            case 'h':
                printf("Usage : %s [options]\n", argv[0]);
                printf("-h, --help       Affiche cette aide\n");
                printf("-P, --port       Port du serveur\n");
                printf("-p, --password   Mot de passe\n");
                printf("-r, --root       Dossier racine\n");
                printf("-m, --multi      Mode multi-client\n");
                return 0;

            case 'P':
                options.port = optarg;
                break;

            case 'p':
                options.password = optarg;
                break;

            case 'r':
                options.root = optarg;
                break;

            case 'm':
                options.multi = 1;
                break;

            default:
                return 1;
        }
    }

    char *end;

    errno = 0;
    long port = strtol(options.port, &end, 10);

    if (errno != 0 || end == options.port ||
        *end != '\0' || port < 1 || port > 65535 ||
        optind != argc) {
        fprintf(stderr, "Erreur : arguments invalides.\n");
        return 1;
    }

    if (options.password == NULL || options.password[0] == '\0') {
        fprintf(stderr, "Erreur : mot de passe obligatoire.\n");
        return 1;
    }

    return server_run(options) == 0 ? 0 : 1;
}