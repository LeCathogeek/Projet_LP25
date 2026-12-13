#include <errno.h>
#include <getopt.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "network.h"
#include "ui.h"

typedef enum action {
    ACTION_NONE,
    ACTION_UPLOAD,
    ACTION_COMPRESS,
    ACTION_DOWNLOAD,
    ACTION_REMOVE
} Action;

typedef struct options {
    char *server;
    char *port;
    char *password;
    char *source;
    Action action;
    int interactive;
} Options;

/**
* Cette procédure permet d'afficher à l'écran la manière d'utiliser le programme.
* Elle est utilisée entre autres lors de l'appel du programme avec l'option -h.
* -------------------------------------------------------------------------------
* @param program -> char*, une chaîne de caractères contenant le nom du programme
* @return -> void
*/
void print_usage(char *program);

/**
* Cette fonction permet d'afficher à l'écran la manière d'utiliser le programme.
* Elle est utilisée entre autres lors de l'appel du programme avec l'option -h.
* -------------------------------------------------------------------------------
* @param options -> Options*, un pointeur sur la structure contenant des informations sur les options données au programme.
* @param action -> Action, l'action que l'on choisit de faire avec le programme.
* @return -> int, 0 si tout se passe normalement, -1 une erreur, si plusieurs options sont utilisées.
*/
int set_action(Options *options, Action action);

/**
* Cette fonction permet de valider un port passé en paramètre pour s'assurer qu'il vérifie les exigences requises.
* ----------------------------------------------------------------------------------------------------------------
* @param value -> char*, une chaîne de caractères contenant le port sélectionné pour communiquer avec le serveur.
* @return -> int, 1 (true) si le port passé en paramètre est valide, 0 (false) sinon.
*/
int valid_port(char *value);

/**
* Cette fonction est utilisée comme gestion des options. Elle utilise les fonctions de la bibliothèque getopt.h notamment.
* ------------------------------------------------------------------------------------------------------------------------
* @param argc -> int, le nombre d'arguments passé en paramètre au programme.
* @param argv -> char**, les différents arguments passés en paramètre au programe.
* @param options -> Options, la structure de données que l'on va modifier pour enregistrer les informations sur les options
* passées en paramètre.
* @return -> int, 0 si tout se passe correctement, 1 si un message d'aide est demandé, -1 sinon.
*/
int parse_options(int argc, char **argv, Options *options);

/**
* Cette procédure permet de lancer la boucle principale
* du programme du côté du client.
* -------------------------------------------------------
* @param options -> Options, le résultat des arguments passés en paramètre par l'utilisateur côté client.
* @return -> int, le code d'erreur de la boucle
*/
int main_client(Options options);