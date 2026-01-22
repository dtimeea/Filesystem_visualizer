#ifndef UTILS_H
#define UTILS_H

#include <sys/stat.h>

// Verifica daca este director
int is_directory(const char *path);

// Verifica daca este fisier
int is_regular_file(const char *path);

// Obtine dimensiunea fisierului
long get_file_size(const char *path);

// Formateaza dimensiunea (ex: 1024 -> "1.0 KB")
void format_size(long size, char *buffer);

// Compara doua stringuri pentru sortare
int compare_strings(const void *a, const void *b);

#endif