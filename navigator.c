#include "navigator.h"
#include "utils.h"
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <unistd.h>
#include <stdio.h>

// Initializeaza navigator
void init_navigator(Navigator *nav) {
    nav->files = malloc(MAX_FILES * sizeof(char*));
    nav->count = 0;
    nav->selected = 0;
    getcwd(nav->current_path, MAX_PATH);
}

// Elibereaza memoria
void free_navigator(Navigator *nav) {
    for (int i = 0; i < nav->count; i++) {
        free(nav->files[i]);
    }
    free(nav->files);
}

// Incarca fisierele din directorul curent
int load_directory(Navigator *nav) {
    DIR *dir;
    struct dirent *entry;
    
    // Elibereaza fisierele vechi
    for (int i = 0; i < nav->count; i++) {
        free(nav->files[i]);
    }
    nav->count = 0;
    nav->selected = 0;
    
    // Deschide directorul
    dir = opendir(nav->current_path);
    if (dir == NULL) {
        return -1;
    }
    
    // Citeste toate fisierele
    while ((entry = readdir(dir)) != NULL && nav->count < MAX_FILES) {
        // Ignora "." dar pastreaza ".."
        if (strcmp(entry->d_name, ".") == 0) {
            continue;
        }
        
        nav->files[nav->count] = malloc(strlen(entry->d_name) + 1);
        strcpy(nav->files[nav->count], entry->d_name);
        nav->count++;
    }
    
    closedir(dir);
    
    // Sorteaza fisierele
    qsort(nav->files, nav->count, sizeof(char*), compare_strings);
    
    return 0;
}

// Navigare in sus
void navigate_up(Navigator *nav) {
    if (nav->selected > 0) {
        nav->selected--;
    }
}

// Navigare in jos
void navigate_down(Navigator *nav) {
    if (nav->selected < nav->count - 1) {
        nav->selected++;
    }
}

// Intrare in folder selectat
int enter_directory(Navigator *nav) {
    if (nav->count == 0) return -1;
    
    char full_path[MAX_PATH];
    get_selected_path(nav, full_path);
    
    // Verifica daca este director
    if (is_directory(full_path)) {
        strcpy(nav->current_path, full_path);
        return load_directory(nav);
    }
    
    return -1;
}

// Inapoi la directorul parinte
int go_back(Navigator *nav) {
    char *last_slash = strrchr(nav->current_path, '/');
    
    if (last_slash != NULL && last_slash != nav->current_path) {
        *last_slash = '\0';
        return load_directory(nav);
    } else if (strcmp(nav->current_path, "/") != 0) {
        strcpy(nav->current_path, "/");
        return load_directory(nav);
    }
    
    return -1;
}

// Obtine numele fisierului selectat
const char* get_selected_file(Navigator *nav) {
    if (nav->count > 0 && nav->selected >= 0 && nav->selected < nav->count) {
        return nav->files[nav->selected];
    }
    return NULL;
}

// Obtine path-ul complet al fisierului selectat
void get_selected_path(Navigator *nav, char *buffer) {
    const char *filename = get_selected_file(nav);
    if (filename != NULL) {
        snprintf(buffer, MAX_PATH, "%s/%s", nav->current_path, filename);
    } else {
        buffer[0] = '\0';
    }
}