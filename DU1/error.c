// error.c
// Řešení IJC-DU1, příklad a), 25.3.2024
// Autor: Dinara Garipova, FIT
// Přeloženo: gcc 11.4

#include "error.h"
#include <stdio.h>
#include <stdlib.h>

/* Tisk varovné zprávy */
void warning(const char *fmt, ...) {
    fprintf(stderr, "Warning: ");
    
    va_list args;
    va_start(args, fmt);
    vfprintf(stderr, fmt, args);
    va_end(args);
    
    fprintf(stderr, "\n");
}

/* Tisk chybové zprávy a ukončení */
void error_exit(const char *fmt, ...) {
    fprintf(stderr, "Error: ");
    
    va_list args;
    va_start(args, fmt);
    vfprintf(stderr, fmt, args);
    va_end(args);
    
    fprintf(stderr, "\n");
    
    exit(1);
}
