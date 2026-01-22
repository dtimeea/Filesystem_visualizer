#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "user_interface.h"
#include "navigator.h"
#include "file_operations.h"
#include "utils.h"

int main() {
    Navigator nav;
    char message[256] = "";
    int running = 1;
    
    // Initializeaza navigator
    init_navigator(&nav);
    
    // Incarca directorul curent
    if (load_directory(&nav) != 0) {
        fprintf(stderr, "Error loading directory\n");
        return 1;
    }
    
    // Initializeaza interfata
    init_ui();
    
    // Bucla principala
    while (running) {
        // Deseneaza interfata
        draw_interface(&nav, message);
        message[0] = '\0';  // Reseteaza mesajul
        
        // Citeste input
        int ch = getch();
        
        switch (ch) {
            case KEY_UP:
                navigate_up(&nav);
                break;
                
            case KEY_DOWN:
                navigate_down(&nav);
                break;
                
            case '\n':  // Enter
            case KEY_ENTER:
                if (enter_directory(&nav) != 0) {
                    strcpy(message, "Cannot open selected item");
                }
                break;
                
            case KEY_BACKSPACE:
            case 127:
            case 8:
                if (go_back(&nav) != 0) {
                    strcpy(message, "Already at root directory");
                }
                break;
                
            case 'c':
            case 'C': {
                // Copiere fisier
                char source_path[MAX_PATH];
                get_selected_path(&nav, source_path);
                
                if (!is_regular_file(source_path)) {
                    strcpy(message, "Can only copy files, not directories");
                    break;
                }
                
                char *dest = get_user_input("Copy to (full path)");
                
                if (strlen(dest) > 0) {
                    if (copy_file(source_path, dest) == 0) {
                        strcpy(message, "File copied successfully");
                        load_directory(&nav);
                    } else {
                        strcpy(message, "Error copying file");
                    }
                }
                
                free(dest);
                break;
            }
                
            case 'm':
            case 'M': {
                // Mutare fisier
                char source_path[MAX_PATH];
                get_selected_path(&nav, source_path);
                
                if (!is_regular_file(source_path)) {
                    strcpy(message, "Can only move files, not directories");
                    break;
                }
                
                char *dest = get_user_input("Move to (full path)");
                
                if (strlen(dest) > 0) {
                    if (move_file(source_path, dest) == 0) {
                        strcpy(message, "File moved successfully");
                        load_directory(&nav);
                    } else {
                        strcpy(message, "Error moving file");
                    }
                }
                
                free(dest);
                break;
            }
                
            case 'd':
            case 'D': {
                // Stergere fisier
                char source_path[MAX_PATH];
                get_selected_path(&nav, source_path);
                
                if (!is_regular_file(source_path)) {
                    strcpy(message, "Can only delete files, not directories");
                    break;
                }
                
                char *confirm = get_user_input("Delete? (yes/no)");
                
                if (strcmp(confirm, "yes") == 0) {
                    if (delete_file(source_path) == 0) {
                        strcpy(message, "File deleted successfully");
                        load_directory(&nav);
                    } else {
                        strcpy(message, "Error deleting file");
                    }
                } else {
                    strcpy(message, "Delete cancelled");
                }
                
                free(confirm);
                break;
            }
                //iesire
            case 'q':
            case 'Q':
                running = 0;
                break;
        }
    }
    
    // Cleanup
    cleanup_ui();
    free_navigator(&nav);
    
    return 0;
}