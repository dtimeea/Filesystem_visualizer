#include "user_interface.h"
#include "utils.h"
#include <string.h>
#include <stdlib.h>

// initializeaza ncurses
void init_ui() {
    initscr();              // initializeaza ecranul
    cbreak();               // Dezactiveaza line buffering(caractere citite imd)
    noecho();               // Nu afisa caracterele tastate
    keypad(stdscr, TRUE);   // Activeaza tastele speciale (sageti)
    curs_set(0);            // Ascunde cursorul
    
    // Activeaza culori daca sunt disponibile

// Deseneaza header
    if (has_colors()) {
        start_color();//culori
        init_pair(1, COLOR_CYAN, COLOR_BLACK);    // directoare
        init_pair(2, COLOR_WHITE, COLOR_BLACK);   // Fisiere
        init_pair(3, COLOR_BLACK, COLOR_CYAN);    // Selectie
        init_pair(4, COLOR_YELLOW, COLOR_BLACK);  // Header
    }
}

// Finalizeaza ncurses
void cleanup_ui() {
    endwin();
}

// Deseneaza header
void draw_header(Navigator *nav) {
    attron(COLOR_PAIR(4) | A_BOLD);//activeaza culoarea
    mvprintw(0, 0, "%-*s", COLS, "Filesystem Visualizer");
    attroff(COLOR_PAIR(4) | A_BOLD);
    
    mvprintw(1, 0, "Path: %s", nav->current_path);
    mvprintw(2, 0, "%.*s", COLS, "================================================================");
}

// Deseneaza lista de fisiere
void draw_file_list(Navigator *nav, int start_y) {
    int max_display = LINES - start_y - 3;  // Spatiu pentru lista
    int start_index = 0;
    
    // Calculeaza de unde sa inceapa afisarea (pentru scrolling)
    if (nav->selected >= max_display) {
        start_index = nav->selected - max_display + 1;
    }
    
    // Deseneaza fisierele
    for (int i = 0; i < max_display && (start_index + i) < nav->count; i++) {
        int file_index = start_index + i;
        char full_path[MAX_PATH];
        snprintf(full_path, MAX_PATH, "%s/%s", nav->current_path, nav->files[file_index]);
        
        // Verifica daca e director sau fisier
        int is_dir = is_directory(full_path);
        
        // Activeaza culoarea si highlight pentru selectie
        if (file_index == nav->selected) {
            attron(COLOR_PAIR(3) | A_BOLD);
        } else if (is_dir) {
            attron(COLOR_PAIR(1));
        } else {
            attron(COLOR_PAIR(2));
        }
        
        // Afiseaza numele
        char display_name[256];
        if (is_dir) {
            snprintf(display_name, sizeof(display_name), "[DIR]  %s", nav->files[file_index]);
        } else {
            long size = get_file_size(full_path);
            char size_str[32];
            format_size(size, size_str);
            snprintf(display_name, sizeof(display_name), "[FILE] %-40s %10s", 
                    nav->files[file_index], size_str);
        }
        
        mvprintw(start_y + i, 2, "%-*s", COLS - 4, display_name);
        
        // Dezactiveaza atributele
        if (file_index == nav->selected) {
            attroff(COLOR_PAIR(3) | A_BOLD);//dezactiveaza culoarea 
        } else if (is_dir) {
            attroff(COLOR_PAIR(1));
        } else {
            attroff(COLOR_PAIR(2));
        }
    }
}

// Deseneaza footer
void draw_footer(const char *message) {
    int footer_y = LINES - 2;
    
    mvprintw(footer_y, 0, "%.*s", COLS, "================================================================");
    mvprintw(footer_y + 1, 0, "%-*s", COLS, "^/:Navigate | Enter:Open | Backspace:Back | C:Copy | M:Move | D:Delete | Q:Quit");
    
    if (message != NULL && strlen(message) > 0) {
        attron(A_BOLD);
        mvprintw(footer_y - 1, 0, "%-*s", COLS, message);
        attroff(A_BOLD);
    }
}

// Deseneaza interfata completa
void draw_interface(Navigator *nav, const char *message) {
    clear();
    draw_header(nav);
    draw_file_list(nav, 3);
    draw_footer(message);
    refresh();
}

// Citeste input de la utilizator
char* get_user_input(const char *prompt) {
    char *input = malloc(1024);
    int footer_y = LINES - 1;
    
    echo();
    curs_set(1);
    
    mvprintw(footer_y, 0, "%-*s", COLS, "");
    mvprintw(footer_y, 0, "%s: ", prompt);
    refresh();
    
    getnstr(input, 1023);
    
    noecho();
    curs_set(0);
    
    return input;
}