#ifndef USER_INTERFACE_H
#define USER_INTERFACE_H

#include "navigator.h"
#include <ncurses.h>

// Initializeaza ncurses
void init_ui();

// Finalizeaza ncurses
void cleanup_ui();

// Deseneaza interfata
void draw_interface(Navigator *nav, const char *message);

// Deseneaza header
void draw_header(Navigator *nav);

// Deseneaza lista de fisiere
void draw_file_list(Navigator *nav, int start_y);

// Deseneaza footer cu instructiuni
void draw_footer(const char *message);

// Citeste input de la utilizator
char* get_user_input(const char *prompt);

#endif