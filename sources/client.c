#include "client.h"

/*
* Cette procédure permet d'afficher à l'écran la manière d'utiliser le programme.
* Elle est utilisée entre autres lors de l'appel du programme avec l'option -h.
* -------------------------------------------------------------------------------
* @param program -> char*, une chaîne de caractères contenant le nom du programme
* @return -> void
*/
void print_usage(char *program) {
    printf("Usage : %s -s SERVEUR [options]\n", program);
    printf("  -h, --help              Affiche cette aide\n");
    printf("  -s, --server ADRESSE    Adresse IP ou nom DNS du serveur\n");
    printf("  -P, --port PORT         Port TCP (défaut : 2121)\n");
    printf("  -p, --password MOT_DE_PASSE\n");
    printf("  -f, --source CHEMIN     Chemin local ou élément distant selon l'action\n");
    printf("  -u, --upload            Envoi brut\n");
    printf("  -z, --compress          Envoi compressé\n");
    printf("  -d, --download          Téléchargement\n");
    printf("  -r, --remove            Suppression côté serveur\n");
    printf("  -i, --interactive       Lance le mode interactif\n");
}

/*
* Cette fonction permet d'afficher à l'écran la manière d'utiliser le programme.
* Elle est utilisée entre autres lors de l'appel du programme avec l'option -h.
* -------------------------------------------------------------------------------
* @param options -> Options*, un pointeur sur la structure contenant des informations sur les options données au programme.
* @param action -> Action, l'action que l'on choisit de faire avec le programme.
* @return -> int, 0 si tout se passe normalement, -1 une erreur, si plusieurs options sont utilisées.
*/
int set_action(Options *options, Action action) {
    if (options->action != ACTION_NONE) {
        fprintf(stderr, "Erreur : une seule action (-u, -z, -d ou -r) peut être choisie.\n");
        return -1;
    }
    options->action = action;
    return 0;
}

/*
* Cette fonction permet de valider un port passé en paramètre pour s'assurer qu'il vérifie les exigences requises.
* ----------------------------------------------------------------------------------------------------------------
* @param value -> char*, une chaîne de caractères contenant le port sélectionné pour communiquer avec le serveur.
* @return -> int, 1 (true) si le port passé en paramètre est valide, 0 (false) sinon.
*/
int valid_port(char *value) {
    char *end = NULL;
    long port;
    if (value == NULL || *value == '\0') {
        return 0;
    }
    errno = 0;
    port = strtol(value, &end, 10);
    return errno == 0 && end != value && *end == '\0' && port >= 1 && port <= 65535;
}

/*
* Cette fonction est utilisée comme gestion des options. Elle utilise les fonctions de la bibliothèque getopt.h notamment.
* ------------------------------------------------------------------------------------------------------------------------
* @param argc -> int, le nombre d'arguments passé en paramètre au programme.
* @param argv -> char**, les différents arguments passés en paramètre au programe.
* @param options -> Options, la structure de données que l'on va modifier pour enregistrer les informations sur les options
* passées en paramètre.
* @return -> int, 0 si tout se passe correctement, 1 si un message d'aide est demandé, -1 sinon.
*/
int parse_options(int argc, char **argv, Options *options) {
    const struct option long_options[] = {
        {"help",        no_argument,       NULL, 'h'},
        {"server",      required_argument, NULL, 's'},
        {"port",        required_argument, NULL, 'P'},
        {"password",    required_argument, NULL, 'p'},
        {"source",      required_argument, NULL, 'f'},
        {"upload",      no_argument,       NULL, 'u'},
        {"compress",    no_argument,       NULL, 'z'},
        {"download",    no_argument,       NULL, 'd'},
        {"remove",      no_argument,       NULL, 'r'},
        {"interactive", no_argument,       NULL, 'i'},
        {NULL,          0,                 NULL,  0}
    };
    int opt;
    options->server = NULL;
    options->port = "2121";
    options->password = NULL;
    options->source = NULL;
    options->action = ACTION_NONE;
    options->interactive = 0;
    while ((opt = getopt_long(argc, argv, ":hs:P:p:f:uzdri", long_options, NULL)) != -1) {
        switch (opt) {
            case 'h':
                print_usage(argv[0]);
                return 1;
            case 's':
                options->server = optarg;
                break;
            case 'P':
                options->port = optarg;
                break;
            case 'p':
                if (optarg[0] == '\0') {
                    fprintf(stderr, "Erreur : le mot de passe ne peut pas être vide.\n");
                    return -1;
                }
                options->password = optarg;
                break;
            case 'f':
                options->source = optarg;
                break;
            case 'u':
                if (set_action(options, ACTION_UPLOAD) != 0) {
                    return -1;
                }
                break;
            case 'z':
                if (set_action(options, ACTION_COMPRESS) != 0) {
                    return -1;
                }
                break;
            case 'd':
                if (set_action(options, ACTION_DOWNLOAD) != 0) {
                    return -1;
                }
                break;
            case 'r':
                if (set_action(options, ACTION_REMOVE) != 0) {
                    return -1;
                }
                break;
            case 'i':
                options->interactive = 1;
                break;
            case ':':
                fprintf(stderr, "Erreur : l'option -%c attend un argument.\n", optopt);
                return -1;
            case '?':
            default:
                fprintf(stderr, "Erreur : option inconnue -%c.\n", optopt);
                return -1;
        }
    }
    if (optind < argc) {
        fprintf(stderr, "Erreur : argument inattendu : %s\n", argv[optind]);
        return -1;
    }
    if (options->server == NULL) {
        fprintf(stderr, "Erreur : l'option --server est requise.\n");
        return -1;
    }
    if (!valid_port(options->port)) {
        fprintf(stderr, "Erreur : port invalide : %s\n", options->port);
        return -1;
    }
    if (options->interactive && options->action != ACTION_NONE) {
        fprintf(stderr, "Erreur : ne combinez pas -i avec une action directe.\n");
        return -1;
    }
    if (options->action == ACTION_NONE) {
        options->interactive = 1;
    }
    if (options->action != ACTION_NONE && options->source == NULL) {
        fprintf(stderr, "Erreur : l'option --source est requise pour cette action.\n");
        return -1;
    }
    return 0;
}