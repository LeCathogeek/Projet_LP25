#include <ncurses.h>
#include <linux/limits.h>
#include <dirent.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#define _XOPEN_SOURCE 700
#define UI_MAX_ENTRIES 256
#define UI_NAME_SIZE 256

// La structure UiEntry, utilisée pour représenter un fichier ou un sous-répertoire dans un répertoire.
typedef struct ui_entry {
    char name[UI_NAME_SIZE]; // Le nom du fichier ou du sous-répertoire.
    off_t size; // La taille de l'entrée.
    int is_directory; // Un entier indiquant si l'entrée est un répertoire ou non.
    int selected; // Un entier indiquant si l'entrée est sélectionnée ou non.
} UiEntry;

// La structure UiPanel, utilisée pour représenter les panneaux se trouvant dans l'interface utilisateur.
// Par exemple le panneau représentant les fichiers situés sur la machine locale du client.
typedef struct ui_panel {
    UiEntry entries[UI_MAX_ENTRIES]; // Un tableau d'UiEntry, tous les fichiers ou sous-répertoires du répertoire courant.
    size_t entry_count; // Le nombre d'entrées.
    size_t cursor; // La position actuelle du curseur.
    char path[PATH_MAX]; // Le path actuel du panneau. La position qui sera affichée à l'écran.
} UiPanel;

/**
 * Cette procédure permet d'ajouter (si c'est possible), une nouvelle entrée à l'UiPanel désiré.
 * On ajoute le nom et si l'entrée est un repertoire ou non comme informations.
 * ---------------------------------------------------------------------------------------------
 * @param panel -> UiPanel*, un pointeur vers l'UiPanel que l'on souhaite modifier.
 * @param name -> char*, la chaîne de caractères contenant le nom de notre nouvelle entrée.
 * @param size -> off_t, la taille du fichier ou du répertoire de la nouvelle entrée.
 * @param is_directory -> int, un entier decrivant si l'entrée est un répertoire ou non.
 * @return -> void
 */
void add_entry(UiPanel *panel, char *name, off_t size, int is_directory);

/**
 * Cette fonction permet d'afficher proprement pour un répertoire donné toutes ses
 * entrées dans un UiPanel.
 * --------------------------------------------------------------------------------
 * @param panel -> UiPanel*, le panneau sur lequel on souhaite afficher nos entrées.
 * @param path -> char*, une chaîne de caractères contenant le chemin du répertoire à afficher sur le panneau.
 * @return -> int, -1 s'il y a eu un problème, 0 sinon.
 */
int refresh_local(UiPanel *panel, char *path);

// Fonction temporaire de démo de l'UI, pas besoin de commentaires.
void refresh_remote_demo(UiPanel *panel, int in_archives);

/**
 * Cette procédure permet de formater proprement selon la taille d'un fichier sa taille afin de la rendre
 * facilement lisible.
 * -----------------------------------------------------------------------------------------------------
 * @param size -> off_t, la taille du fichier dont on veut formater la taille.
 * @param buffer -> char*, le buffer qui permet d'afficher la taille formatée.
 * @param buffer_size -> size_t, la taille du buffer.
 * @return -> void
 */
void format_size(off_t size, char *buffer, size_t buffer_size);

/**
 * Cette fonction est utilisée pour dessiner un panneau (soit celui de la machine locale, soit celui du serveur).
 * --------------------------------------------------------------------------------------------------------------
 * @param panel -> UiPanel*, un pointeur vers le panneau qu'il faut dessiner.
 * @param y -> int, la position y du panneau.
 * @param x -> int, la position x du panneau.
 * @param height -> int, la hauteur du panneau.
 * @param width -> int, la longueur du panneau.
 * @param title -> char*, le titre que l'on affichera au-dessus du panneau
 * @param active -> int, un entier décrivant si le panneau actuellement sélectionné est celui-ci même.
 * @return -> void
 */
void draw_panel(UiPanel *panel, int y, int x, int height, int width, char *title, int active);

/**
 * Cette fonction permet d'afficher l'UI toute entière.
 * ----------------------------------------------------
 * @param local -> UiPanel*, un pointeur vers la structure du panneau représentant les répertoires et fichiers
 * de notre machine.
 * @param remote -> UiPanel*, un pointeur vers la structure du panneau représentant les répertoires et fichiers
 * du serveur.
 * @param active_panel -> int, un entier décrivant si le panneau actif est celui de la machine du client
 * ou celui du serveur.
 * @param status -> char*, une chaîne de caractères qui est utilisée par le programme pour afficher le statut
 * actuel du programme.
 * @return -> void
 */
void draw_screen(UiPanel *local, UiPanel *remote, int active_panel, char *status);

/**
 * Cette procédure permet en toute simplicité de bouger le curseur sur le panneau sur lequel il est présent.
 * ---------------------------------------------------------------------------------------------------------
 * @param panel -> UiPanel*, un pointeur vers l'UiPanel sur lequel on souhaite modifier la position du pointeur.
 * @param direction -> int, la direction dans laquelle on souhaite déplacer le pointeur (-1 pour remonter, 1 pour descendre).
 * @return -> void
 */
void move_cursor(UiPanel *panel, int direction);

/**
 * Cette fonction permet de changer de répertoire dans la machine locale.
 * ----------------------------------------------------------------------
 * @param panel -> UiPanel*, un pointeur vers la structure du panneau contenant les entrées de la machine du client.
 * @param status -> char*, une chaîne de caractères utilisée par l'application pour afficher le statut actuel du programme.
 * @param status_size -> size_t, la taille en octet du paramètre status.
 * @return -> int, 0 si tout se passe correctement, -1 en cas d'erreur.
 */
int enter_local_directory(UiPanel *panel, char *status, size_t status_size);

// Fonction temporaire de démo de l'UI, pas besoin de commentaires.
void enter_remote_demo(UiPanel *panel, int *in_archives, char *status, size_t status_size);

/** 
* Cette fonction permet de lancer l'interface utilisateur du client avec ncurses en entrant dans la boucle principale du programme.
* ---------------------------------------------------------------------------------------------------------------------------------
* @param local_path -> char*, le répertoire initial que l'on va afficher dans notre interface.
* @return -> int, un entier décrivant ce qu'il s'est passé dans la fonction.
*/
int ui_run(char *local_path);