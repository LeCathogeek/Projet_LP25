#include "../include/ui.h"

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
void add_entry(UiPanel *panel, char *name, off_t size, int is_directory) {
    UiEntry *entry;

    // On s'assure que l'on dispose d'assez de place dans l'UiPanel.
    if (panel->entry_count >= UI_MAX_ENTRIES) {
        return;
    }

    entry = &panel->entries[panel->entry_count];

    // On affiche l'entrée.
    snprintf(entry->name, sizeof(entry->name), "%s", name);

    // On paramètre correctement notre entrée avec les informations passées en paramètre.
    entry->size = size;
    entry->is_directory = is_directory;
    entry->selected = 0;

    // On incrémente le nombre d'entrées de l'UiPanel
    panel->entry_count++;
}

/**
 * Cette fonction permet d'afficher proprement pour un répertoire donné toutes ses
 * entrées dans un UiPanel.
 * --------------------------------------------------------------------------------
 * @param panel -> UiPanel*, le panneau sur lequel on souhaite afficher nos entrées.
 * @param path -> char*, une chaîne de caractères contenant le chemin du répertoire à afficher sur le panneau.
 * @return -> int, -1 s'il y a eu un problème, 0 sinon.
 */
int refresh_local(UiPanel *panel, char *path) {

    // On ouvre le répertoire désiré. 
    DIR *directory;
    struct dirent *item;
    directory = opendir(path);

    // On quitte la fonction si on n'arrive pas à ouvrir le répertoire.
    if (directory == NULL) {
        return -1;
    }

    // On initialise correctement notre UiPanel avec un nombre d'entrées et un positionnement à 0.
    panel->entry_count = 0;
    panel->cursor = 0;

    // On affiche notre nouvel UiPanel.
    snprintf(panel->path, sizeof(panel->path), "%s", path);
    add_entry(panel, "..", 0, 1);
    errno = 0;

    // On parcourt notre répertoire.
    while ((item = readdir(directory)) != NULL) {

        // Pour chaque élément on prépare une variable pour enregistrer son nom.
        char item_path[PATH_MAX];
        struct stat info;

        // On passe les cas particuliers (les paths . et .. entre autres).
        if (strcmp(item->d_name, ".") == 0 || strcmp(item->d_name, "..") == 0) {
            continue;
        }
        if (snprintf(item_path, sizeof(item_path), "%s/%s", path, item->d_name) >= (int)sizeof(item_path)) {
            continue;
        }
        if (lstat(item_path, &info) == -1) {
            continue;
        }

        // On ajoute l'entrée à notre panneau.
        add_entry(panel, item->d_name, info.st_size, S_ISDIR(info.st_mode));
    }

    // On s'assure qu'il n'y a pas d'erreur, sinon on retourne un code d'erreur -1.
    if (errno != 0) {
        int saved_errno = errno;
        closedir(directory);
        errno = saved_errno;
        return -1;
    }

    // On ferme proprement notre répertoire.
    return closedir(directory);
}

// Fonction temporaire de démo de l'UI, pas besoin de commentaires.
void refresh_remote_demo(UiPanel *panel, int in_archives) {
    panel->entry_count = 0;
    panel->cursor = 0;
    if (in_archives) {
        snprintf(panel->path, sizeof(panel->path), "/srv/ftp/archives");
        add_entry(panel, "..", 0, 1);
        add_entry(panel, "old.log", 16384, 0);
    } else {
        snprintf(panel->path, sizeof(panel->path), "/srv/ftp");
        add_entry(panel, "..", 0, 1);
        add_entry(panel, "archives", 0, 1);
        add_entry(panel, "partage", 0, 1);
        add_entry(panel, "notes.txt", 12288, 0);
        add_entry(panel, "secret.key", 0, 0);
    }
}

/**
 * Cette procédure permet de formater proprement selon la taille d'un fichier sa taille afin de la rendre
 * facilement lisible.
 * -----------------------------------------------------------------------------------------------------
 * @param size -> off_t, la taille du fichier dont on veut formater la taille.
 * @param buffer -> char*, le buffer qui permet d'afficher la taille formatée.
 * @param buffer_size -> size_t, la taille du buffer.
 * @return -> void
 */
void format_size(off_t size, char *buffer, size_t buffer_size) {

    // Cas du fichier de plus d'un giga-octet
    if (size >= 1024 * 1024 * 1024) {
        snprintf(buffer, buffer_size, "%.1fG", (double) size / (1024.0 * 1024.0 * 1024.0));
    }

    // Cas du fichier de plus d'un méga-octet
     else if (size >= 1024 * 1024) {
        snprintf(buffer, buffer_size, "%.1fM", (double) size / (1024.0 * 1024.0));
    }

    // Cas du fichier de plus d'un kilo-octet
     else if (size >= 1024) {
        snprintf(buffer, buffer_size, "%.1fK", (double) size / 1024.0);
    } 

    // Cas du fichier plus petit qu'un kilo-octet
    else {
        snprintf(buffer, buffer_size, "%lld", (long long) size);
    }
}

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
void draw_panel(UiPanel *panel, int y, int x, int height, int width, char *title, int active) {

    // On initialise quelques variables nécessaires au bon affichage (la fenêtre, le nombre de lignes...)
    WINDOW *window = newwin(height, width, y, x);
    int visible_rows = height - 4;
    size_t first;

    // On arrête tout de suite le sous-programme en cas de problème lors de la création de la fenêtre.
    if (window == NULL) {
        return;
    }

    // On affiche en gras le titre du panneau (machine locale ou serveur) selon si le panneau est sélectionné ou non?
    if (active) {
        wattron(window, A_BOLD);
    }
    box(window, 0, 0);
    mvwaddnstr(window, 0, 2, title, width - 4);
    wattroff(window, A_BOLD);

    // On affiche ensuite le chemin actuel dans lequel l'utilisateur est situé, ainsi qu'un petit séparateur pour faire plus joli.
    mvwaddnstr(window, 1, 2, panel->path, width - 4);
    mvwhline(window, 2, 1, ACS_HLINE, width - 2);


    if (panel->cursor >= (size_t)visible_rows) {
        first = panel->cursor - (size_t) visible_rows + 1;
    }
    else {
        first = 0;
    }

    // On affiche chacune des entrées trouvées dans le répertoire sur une ligne.
    for (int row = 0; row < visible_rows; ++row) {
        size_t index = first + (size_t)row;
        const UiEntry *entry;
        char size_text[16];
        char line[UI_NAME_SIZE + 32];
        if (index >= panel->entry_count) {
            break;
        }
        entry = &panel->entries[index];
        format_size(entry->size, size_text, sizeof(size_text));
        snprintf(line, sizeof(line), "%c [%c] %-*.*s %7s", entry->selected ? '*' : ' ', entry->is_directory ? 'D' : 'F', width - 18, width - 18, entry->name, size_text);
        if (index == panel->cursor) {
            wattron(window, A_REVERSE);
        }
        mvwaddnstr(window, row + 3, 2, line, width - 4);
        if (index == panel->cursor) {
            wattroff(window, A_REVERSE);
        }
    }

    // On rafraîchit afin que l'on affiche notre surface.
    wnoutrefresh(window);
    delwin(window);
}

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
void draw_screen(UiPanel *local, UiPanel *remote, int active_panel, char *status) {

    // On définit un certain nombre de variables utiles pour l'affichhage (le nombre de lignes et de colonnes entre autres)
    int rows;
    int columns;
    
    size_t selected_count = 0;

    getmaxyx(stdscr, rows, columns);
    erase();

    int panel_width = columns / 2;
    int panel_height = rows - 7;

    // On met en place une securité si jamais le terminal est trop petit, et dans ce cas on arrête le sous-programme.
    if (rows < 24 || columns < 80) {
        mvaddstr(0, 0, "Terminal trop petit : taille minimale 80 x 24.");
        mvaddstr(2, 0, "Agrandissez la fenetre ou appuyez sur Q pour quitter.");
        refresh();
        return;
    }

    // On compte le nombre de fichiers et répertoires sélectionnés sur notre machine locale.
    for (size_t i = 0; i < local->entry_count; ++i) {
        selected_count += local->entries[i].selected != 0;
    }

    // On affiche en gras notre titre
    attron(A_BOLD);
    mvaddstr(0, 2, "Super serveur de LP25.");
    attroff(A_BOLD);
    wnoutrefresh(stdscr);

    // On affiche les panneaux de notre machine et du serveur
    draw_panel(local, 2, 0, panel_height, panel_width, "Votre machine locale", active_panel == 0);
    draw_panel(remote, 2, panel_width, panel_height, columns - panel_width, "Faux serveur", active_panel == 1);
    doupdate();

    // On affiche ensuite une suite d'instructions utiles pour l'utilisateur en bas du terminal
    mvprintw(rows - 4, 1, "Selection locale : %zu element(s)", selected_count);
    mvaddnstr(rows - 3, 1, "Fleches: bouger  Entree: ouvrir  Espace: selection  Tab: panneau", columns - 2);
    mvaddnstr(rows - 2, 1, "U/Z/D/R: actions reseau non reliees  Q: quitter",  columns - 2);
    mvaddnstr(rows - 1, 1, status, columns - 2);
    doupdate();
}

/**
 * Cette procédure permet en toute simplicité de bouger le curseur sur le panneau sur lequel il est présent.
 * ---------------------------------------------------------------------------------------------------------
 * @param panel -> UiPanel*, un pointeur vers l'UiPanel sur lequel on souhaite modifier la position du pointeur.
 * @param direction -> int, la direction dans laquelle on souhaite déplacer le pointeur (-1 pour remonter, 1 pour descendre).
 * @return -> void
 */
void move_cursor(UiPanel *panel, int direction) {

    // Cas spécial où il n'y aurait aucune entrée dans le répertoire.
    if (panel->entry_count == 0) {
        return;
    }

    // Cas de la montée.
    if (direction < 0 && panel->cursor > 0) {
        --panel->cursor;

    // Cas de la descente.
    } else if (direction > 0 && panel->cursor + 1 < panel->entry_count) {
        ++panel->cursor;
    }
}

/**
 * Cette fonction permet de changer de répertoire dans la machine locale.
 * ----------------------------------------------------------------------
 * @param panel -> UiPanel*, un pointeur vers la structure du panneau contenant les entrées de la machine du client.
 * @param status -> char*, une chaîne de caractères utilisée par l'application pour afficher le statut actuel du programme.
 * @param status_size -> size_t, la taille en octet du paramètre status.
 * @return -> int, 0 si tout se passe correctement, -1 en cas d'erreur.
 */
int enter_local_directory(UiPanel *panel, char *status, size_t status_size) {

    // On enregistre dans la variable entry l'entrée sur laquelle se trouve le pointeur.
    UiEntry *entry = &panel->entries[panel->cursor];
    char candidate[PATH_MAX];
    char resolved[PATH_MAX];

    // On prépare une strcture stat pour pouvoir utiliser la fonction stat.
    struct stat info;

    // Dans le cas d'un fichier, on ne peut pas entrer dans un répertoire.
    if (!entry->is_directory) {
        snprintf(status, status_size, "Selectionnez un répertoire pour naviguer.");
        return 0;
    }

    // On effectue une série de tests permettant de vérifier si l'ouverture du répertoire est possible.
    if (snprintf(candidate, sizeof(candidate), "%s/%s", panel->path, entry->name) >= (int) sizeof(candidate) || realpath(candidate, resolved) == NULL || stat(resolved, &info) == -1 || !S_ISDIR(info.st_mode)) {
        snprintf(status, status_size, "Impossible d'ouvrir ce répertoire.");
        return 0;
    }

    // On utilise notre fonction refresh_local pour afficher correctement le répertoire.
    // Toutefois cette fonction possède une sécurité avec errno pour s'assurer qu'il n'y a pas eu d'erreur.
    // S'il y en a eu une, on affiche un message d'erreur.
    if (refresh_local(panel, resolved) == -1) {
        snprintf(status, status_size, "Erreur de lecture du répertoire : %s", strerror(errno));
        return -1;
    }

    // Si tout s'est bien passé, on affiche le nouveau répertoire courant.
    snprintf(status, status_size, "Répertoire local : %s", resolved);
    return 0;
}

// Fonction temporaire de démo de l'UI, pas besoin de commentaires.
void enter_remote_demo(UiPanel *panel, int *in_archives, char *status, size_t status_size) {
    const UiEntry *entry = &panel->entries[panel->cursor];
    if (!entry->is_directory) {
        snprintf(status, status_size,
                 "Panneau distant fictif : aucune commande n'est envoyee.");
        return;
    }
    if (strcmp(entry->name, "..") == 0) {
        *in_archives = 0;
    } else if (!*in_archives && strcmp(entry->name, "archives") == 0) {
        *in_archives = 1;
    } else {
        snprintf(status, status_size,
                 "Ce répertoire distant de demonstration n'est pas implemente.");
        return;
    }
    refresh_remote_demo(panel, *in_archives);
}

/** 
* Cette fonction permet de lancer l'interface utilisateur du client avec ncurses en entrant dans la boucle principale du programme.
* ---------------------------------------------------------------------------------------------------------------------------------
* @param local_path -> char*, le répertoire initial que l'on va afficher dans notre interface.
* @return -> int, un entier décrivant ce qu'il s'est passé dans la fonction.
*/
int ui_run(char *local_path) {
    UiPanel local = {0};
    UiPanel remote = {0};
    char initial_path[PATH_MAX];
    char resolved[PATH_MAX];

    // Une chaîne de caractères qui contiendra l'état actuel de la connexion.
    // Mais tant qu'on n'aura pas terminé la partie serveur proprement, on ne va garder qu'une chaîne prédéfinie.
    char status[256] = "Serveur distant fictif : aucun acces reseau.";

    // Une variable qui traquera le panneau sur lequel on se trouve.
    int active_panel = 0;

    // Variable à supprimer dès que la partie serveur est opérationelle.
    int in_archives = 0;
    int key;
    int result = 0;
    if (local_path == NULL) {
        local_path = ".";
    }
    if (realpath(local_path, resolved) == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le chemin local '%s': %s\n", local_path, strerror(errno));
        return -1;
    }
    snprintf(initial_path, sizeof(initial_path), "%s", resolved);
    if (refresh_local(&local, initial_path) == -1) {
        fprintf(stderr, "Impossible de lire le repertoire '%s': %s\n", initial_path, strerror(errno));
        return -1;
    }
    refresh_remote_demo(&remote, 0);
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    timeout(100);

    // Notre boucle principale s'exécute tant que l'utilisateur n'appuie pas sur la touche "Q".
    while ((key = getch()) != 'q' && key != 'Q') {

        // On garde en mémoire dans le pointeur active, l'adresse mémoire de l'UiPanel courant.
        UiPanel *active;
        if (active_panel == 0) {
            active = &local;
        }
        else {
            active = &remote;
        }

        // On effectue les actions adaptées en fonction de la touche sur laquelle l'utilisateur appuie.
        switch (key) {

        // Avec la touche vers le haut, on monte le curseur de sélection.
        case KEY_UP:
            move_cursor(active, -1);
            break;
        
        // Avec la touche vers le bas, on descend le curseur de sélection.
        case KEY_DOWN:
            move_cursor(active, 1);
            break;

        // En cas de tabulation, on change de UiPanel sélectionné, soit le panneau du client, soit celui du serveur.
        case '\t':
            active_panel = 1 - active_panel;
            break;

        // Si on appuie sur Espace, on entre en mode sélection.
        case ' ':
            if (active_panel == 0 && local.entry_count > 0) {
                local.entries[local.cursor].selected = (! local.entries[local.cursor].selected);

            // On devra supprimer cette exception lorsque le serveur fonctionnera.
            } else if (active_panel == 1) {
                snprintf(status, sizeof(status), "Selection distante indisponible en mode demo.");
            }
            break;

        // Le cas des touches d'Entrée sont toutes regroupées ici
        case '\n':
        case '\r':
        case KEY_ENTER:
            if (active_panel == 0) {
            
                // Si on est actuellement dans le panneau de notre machine, on entre à l'intérieur du répertoire.
                if (enter_local_directory(&local, status, sizeof(status)) == -1) {
                    result = -1;
                }
            } else {

                // Sinon, c'est le cas du répertoire de démonstration qui sera supprimé par la suite.
                enter_remote_demo(&remote, &in_archives, status, sizeof(status));
            }
            break;
        default:
            break;
        }
        draw_screen(&local, &remote, active_panel, status);
    }
    endwin();
    return result;
}