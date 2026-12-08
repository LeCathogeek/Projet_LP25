#include <ncurses.h>
#include <errno.h>
#include <getopt.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum action {
    ACTION_NONE,
    ACTION_UPLOAD,
    ACTION_COMPRESS,
    ACTION_DOWNLOAD,
    ACTION_REMOVE
};

struct options {
    const char *server;
    const char *port;
    const char *password;
    const char *source;
    enum action action;
    int interactive;
};

/*
* Cette fonction permet d'afficher à l'écran la manière d'utiliser le programme.
* Elle est utilisée entre autres lors de l'appel du programme avec l'option -h.
* -------------------------------------------------------------------------------
* @param
* @return -> void
*/
static void print_usage(const char *program);

/*
* Cette fonction permet d'afficher à l'écran la manière d'utiliser le programme.
* Elle est utilisée entre autres lors de l'appel du programme avec l'option -h.
* -------------------------------------------------------------------------------
* @param
* @return -> void
*/
static int set_action(struct options *options, enum action action);

/*
* Cette fonction permet d'afficher à l'écran la manière d'utiliser le programme.
* Elle est utilisée entre autres lors de l'appel du programme avec l'option -h.
* -------------------------------------------------------------------------------
* @param
* @return -> void
*/
static int valid_port(const char *value);

/*
* Cette fonction permet d'afficher à l'écran la manière d'utiliser le programme.
* Elle est utilisée entre autres lors de l'appel du programme avec l'option -h.
* -------------------------------------------------------------------------------
* @param
* @return -> void
*/
static int parse_options(int argc, char **argv, struct options *options);