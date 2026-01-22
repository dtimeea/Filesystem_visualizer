#include "utils.h"
#include <sys/stat.h>
#include <string.h>
#include <stdio.h>

// Verifica daca este director
int is_directory(const char *path) {
    struct stat st;
    if (stat(path, &st) == 0) {
        return S_ISDIR(st.st_mode);
    }
    return 0;
}

// Verifica daca este fisier
int is_regular_file(const char *path) {
    struct stat st;
    if (stat(path, &st) == 0) {
        return S_ISREG(st.st_mode);
    }
    return 0;
}

// Obtine dimensiunea fisierului
long get_file_size(const char *path) {
    struct stat st;
    if (stat(path, &st) == 0) {
        return st.st_size;
    }
    return 0;
}

// Formateaza dimensiunea
void format_size(long size, char *buffer) {
    if (size < 1024) {
        sprintf(buffer, "%ld B", size);
    } else if (size < 1024 * 1024) {
        sprintf(buffer, "%.1f KB", size / 1024.0);
    } else if (size < 1024 * 1024 * 1024) {
        sprintf(buffer, "%.1f MB", size / (1024.0 * 1024.0));
    } else {
        sprintf(buffer, "%.1f GB", size / (1024.0 * 1024.0 * 1024.0));
    }
}

// Compara stringuri pentru sortare
int compare_strings(const void *a, const void *b) {
    return strcmp(*(const char **)a, *(const char **)b);
}