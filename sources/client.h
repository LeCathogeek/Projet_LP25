#include <ncurses.h>
#include <errno.h>
#include <getopt.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum action {
    ACTION_NONE,
    ACTION_UPLOAD,
    ACTION_COMPRESS,
    ACTION_DOWNLOAD,
    ACTION_REMOVE
} Action;

typedef struct options {
    const char *server;
    const char *port;
    const char *password;
    const char *source;
    Action action;
    int interactive;
} Options;

/*
* Cette procédure permet d'afficher à l'écran la manière d'utiliser le programme.
* Elle est utilisée entre autres lors de l'appel du programme avec l'option -h.
* -------------------------------------------------------------------------------
* @param program -> char*, une chaîne de caractères contenant le nom du programme
* @return -> void
*/
void print_usage(char *program);

/*
* Cette fonction permet d'afficher à l'écran la manière d'utiliser le programme.
* Elle est utilisée entre autres lors de l'appel du programme avec l'option -h.
* -------------------------------------------------------------------------------
* @param
* @return -> void
*/
int set_action(Options *options, enum action action);

/*
* Cette fonction permet d'afficher à l'écran la manière d'utiliser le programme.
* Elle est utilisée entre autres lors de l'appel du programme avec l'option -h.
* -------------------------------------------------------------------------------
* @param value -> char*, 
* @return -> int, 0 si tout se passe normalement, -1 une erreur, si plusieurs options sont utilisées.
*/
int valid_port(char *value);

/*
* Cette fonction permet d'afficher à l'écran la manière d'utiliser le programme.
* Elle est utilisée entre autres lors de l'appel du programme avec l'option -h.
* -------------------------------------------------------------------------------
* @param
* @return -> void
*/
int parse_options(int argc, char **argv, Options *options);