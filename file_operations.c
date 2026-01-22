#include "file_operations.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

// Copiaza un fisier
int copy_file(const char *source, const char *destination) {
    FILE *src, *dst;
    char buffer[4096];
    size_t bytes;
    
    // Deschide fisierul sursa
    src = fopen(source, "rb");
    if (src == NULL) {
        return -1;
    }
    
    // Deschide fisierul destinatie
    dst = fopen(destination, "wb");
    if (dst == NULL) {
        fclose(src);
        return -1;
    }
    
    // Copiaza continutul
    while ((bytes = fread(buffer, 1, sizeof(buffer), src)) > 0) {
        if (fwrite(buffer, 1, bytes, dst) != bytes) {
            fclose(src);
            fclose(dst);
            return -1;
        }
    }
    
    fclose(src);
    fclose(dst);
    return 0;
}

// Muta un fisier
int move_file(const char *source, const char *destination) {
    // Incearca rename (mai rapid)
    if (rename(source, destination) == 0) {
        return 0;
    }
    
    // Daca rename nu merge, copiaza si sterge
    if (copy_file(source, destination) == 0) {
        if (unlink(source) == 0) {
            return 0;
        }
    }
    
    return -1;
}

// Sterge un fisier
int delete_file(const char *path) {
    return unlink(path);
}