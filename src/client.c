#include "../include/client.h"

/**
* Cette procédure permet d'afficher à l'écran la manière d'utiliser le programme.
* Elle est utilisée entre autres lors de l'appel du programme avec l'option -h.
* -------------------------------------------------------------------------------
* @param program -> char*, une chaîne de caractères contenant le nom du programme
* @return -> void
*/
void print_usage(char *program) {

    // On ne fait dans cette fonction que plusieurs printf successifs pour afficher
    // l'aide demandée.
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

/**
* Cette fonction permet d'afficher à l'écran la manière d'utiliser le programme.
* Elle est utilisée entre autres lors de l'appel du programme avec l'option -h.
* -------------------------------------------------------------------------------
* @param options -> Options*, un pointeur sur la structure contenant des informations sur les options données au programme.
* @param action -> Action, l'action que l'on choisit de faire avec le programme.
* @return -> int, 0 si tout se passe normalement, -1 une erreur, si plusieurs options sont utilisées.
*/
int set_action(Options *options, Action action) {

    // On s'assure qu'aucune action n'a déjà été demandée.
    // Si oui, on enregistre la nouvelle action, sinon on affiche un message d'erreur.
    if (options->action != ACTION_NONE) {
        fprintf(stderr, "Erreur : une seule action (-u, -z, -d ou -r) peut être choisie.\n");
        return -1;
    }
    options->action = action;
    return 0;
}

/**
* Cette fonction permet de valider un port passé en paramètre pour s'assurer qu'il vérifie les exigences requises.
* ----------------------------------------------------------------------------------------------------------------
* @param value -> char*, une chaîne de caractères contenant le port sélectionné pour communiquer avec le serveur.
* @return -> int, 1 (true) si le port passé en paramètre est valide, 0 (false) sinon.
*/
int valid_port(char *value) {
    char *end = NULL;
    long port;

    // On renvoie 0 immédiatement si le port passé en paramètre est une chaîne vide.
    if (value == NULL || *value == '\0') {
        return 0;
    }
    errno = 0;

    // On convertit la valeur passée en paramètre en entier.
    port = strtol(value, &end, 10);

    // On renvoie 1 (true) seulement si il n'y a eu aucune erreur et que la valeur du port
    // est bien comprise entre 1 et 65535.
    return errno == 0 && end != value && *end == '\0' && port >= 1 && port <= 65535;
}

/**
* Cette fonction est utilisée comme gestion des options. Elle utilise les fonctions de la bibliothèque getopt.h notamment.
* ------------------------------------------------------------------------------------------------------------------------
* @param argc -> int, le nombre d'arguments passé en paramètre au programme.
* @param argv -> char**, les différents arguments passés en paramètre au programe.
* @param options -> Options, la structure de données que l'on va modifier pour enregistrer les informations sur les options
* passées en paramètre.
* @return -> int, 0 si tout se passe correctement, 1 si un message d'aide est demandé, -1 sinon.
*/
int parse_options(int argc, char **argv, Options *options) {

    // On commence par construire la structure dont on aura besoin pour uriliser getopt_long.
    // On la remplit simplement avec les consignes de l'énoncé.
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

    // On initialise la structure options en lui donnant des valeurs par défaut.
    options->server = NULL;
    options->port = "2121";
    options->password = NULL;
    options->source = NULL;
    options->action = ACTION_NONE;
    options->interactive = 0;

    // On vérifie l'ensemble des arguments passés en paramètre au programme.
    while ((opt = getopt_long(argc, argv, ":hs:P:p:f:uzdri", long_options, NULL)) != -1) {
        switch (opt) {

            // Pour h, on affiche le message d'aide.
            case 'h':
                print_usage(argv[0]);
                return 1;

            // Pour s, on enregistre l'adresse IP du seveur.
            case 's':
                options->server = optarg;
                break;
            
            // Pour P on enregistre le port du serveur.
            case 'P':
                options->port = optarg;
                break;

            // Pour p, on enregistre le mot de passe du serveur et on vérifie qu'il n'est pas vide.
            case 'p':
                if (optarg[0] == '\0') {
                    fprintf(stderr, "Erreur : le mot de passe ne peut pas être vide.\n");
                    return -1;
                }
                options->password = optarg;
                break;

            // Pour f, on enregistre la source souhaitée.
            case 'f':
                options->source = optarg;
                break;

            // Pour u, on enregistre que l'action souhaitée est l'upload.
            case 'u':
                if (set_action(options, ACTION_UPLOAD) != 0) {
                    return -1;
                }
                break;

            // Pour z, on enregistre que l'action souhaitée est la compression.
            case 'z':
                if (set_action(options, ACTION_COMPRESS) != 0) {
                    return -1;
                }
                break;

            // Pour d, on enregistre que l'action souhaitée est le téléchargement.
            case 'd':
                if (set_action(options, ACTION_DOWNLOAD) != 0) {
                    return -1;
                }
                break;
            
            // Pour r, on enregistre que l'action souhaitée est la supression.
            case 'r':
                if (set_action(options, ACTION_REMOVE) != 0) {
                    return -1;
                }
                break;

            // Pour i, on passe le programme en mode interactif.
            case 'i':
                options->interactive = 1;
                break;

            // On traite ensuite les cas spéciaux.
            case ':':
                fprintf(stderr, "Erreur : l'option -%c attend un argument.\n", optopt);
                return -1;
            case '?':
            default:
                fprintf(stderr, "Erreur : option inconnue -%c.\n", optopt);
                return -1;
        }
    }

    // On traite le cas où le nombre d'arguments n'est pas cohérent.
    if (optind < argc) {
        fprintf(stderr, "Erreur : argument inattendu : %s\n", argv[optind]);
        return -1;
    }

    // On demande de relancer le programme en précisant le serveur si ça n'a pas été fait.
    if (options->server == NULL) {
        fprintf(stderr, "Erreur : l'option --server est requise.\n");
        return -1;
    }

    // On demande la même chose pour le port.
    if (!valid_port(options->port)) {
        fprintf(stderr, "Erreur : port invalide : %s\n", options->port);
        return -1;
    }

    // On affiche un message si l'utilisateur souhaite l'affichage interactif et une commande simple en même temps.
    if (options->interactive && options->action != ACTION_NONE) {
        fprintf(stderr, "Erreur : ne combinez pas -i avec une action directe.\n");
        return -1;
    }

    // Si aucune commande simple n'a été précisée, on passe en mode interactif.
    if (options->action == ACTION_NONE) {
        options->interactive = 1;
    }

    // Si on n'est pas en mode interactif mais qu'on n'a précisé aucune source, on demande de réessayer avec cette option.
    if (options->action != ACTION_NONE && options->source == NULL) {
        fprintf(stderr, "Erreur : l'option --source est requise pour cette action.\n");
        return -1;
    }
    return 0;
}

/**
* Cette procédure permet de lancer la boucle principale
* du programme du côté du client.
* -------------------------------------------------------
* @param options -> Options, le résultat des arguments passés en paramètre par l'utilisateur côté client.
* @return -> int, le code d'erreur de la boucle
*/
int main_client(Options options) {
    net_connect(options.server, options.port);

    // Si l'utilisateur a lancé le programme en mode interactif, on affiche l'interface utilisateur.
    if (options.interactive) {
        ui_run(options.source);
    }
    return 0;
}
