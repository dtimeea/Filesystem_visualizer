#ifndef FILE_OPERATIONS_H
#define FILE_OPERATIONS_H

// Copiaza un fisier
int copy_file(const char *source, const char *destination);

// Muta un fisier
int move_file(const char *source, const char *destination);

// Sterge un fisier
int delete_file(const char *path);

#endif