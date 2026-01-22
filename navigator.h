#ifndef NAVIGATOR_H
#define NAVIGATOR_H

#define MAX_FILES 1000
#define MAX_PATH 4096

typedef struct {
    char **files;           // Lista de fisiere/foldere
    int count;              // Numar total de fisiere
    int selected;           // Index-ul fisierului selectat
    char current_path[MAX_PATH];  // Path-ul directorului curent
} Navigator;

// Initializeaza navigator
void init_navigator(Navigator *nav);

// Elibereaza memoria
void free_navigator(Navigator *nav);

// Incarca fisierele din directorul curent
int load_directory(Navigator *nav);

// Navigare in sus
void navigate_up(Navigator *nav);

// Navigare in jos
void navigate_down(Navigator *nav);

// Intrare in folder selectat
int enter_directory(Navigator *nav);

// Inapoi la directorul parinte
int go_back(Navigator *nav);

// Obtine numele fisierului selectat
const char* get_selected_file(Navigator *nav);

// Obtine path-ul complet al fisierului selectat
void get_selected_path(Navigator *nav, char *buffer);

#endif