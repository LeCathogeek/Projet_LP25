#include <ncurses.h>
#include <linux/limits.h>

#define _XOPEN_SOURCE 700
#define UI_MAX_ENTRIES 256
#define UI_NAME_SIZE 256

typedef struct ui_entry {
    char name[UI_NAME_SIZE];
    off_t size;
    int is_directory;
    int selected;
} UiEntry;

typedef struct ui_panel {
    UiEntry entries[UI_MAX_ENTRIES];
    size_t entry_count;
    size_t cursor;
    char path[PATH_MAX];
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
 * @param path -> char*, une chaîne de caractères contenant le chemin du dossier à afficher sur le panneau.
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

void draw_panel(UiPanel *panel, int y, int x, int height, int width, char *title, int active);

void draw_screen(UiPanel *local, UiPanel *remote, int active_panel, char *status);

void move_cursor(UiPanel *panel, int direction);

int enter_local_directory(UiPanel *panel, char *status, size_t status_size);

void enter_remote_demo(UiPanel *panel, int *in_archives, char *status, size_t status_size);

/** 
* Cette fonction permet de lancer l'interface utilisateur du client avec ncurses.
* --------------------------------------------------------------------------------
* @param local_path -> char*, le répertoire initial que l'on va afficher dans notre interface.
* @return -> int, 0 ou un code d'erreur si on a un problème.
*/
int ui_run(char *local_path);