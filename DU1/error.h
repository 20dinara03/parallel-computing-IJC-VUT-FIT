// error.h
// Řešení IJC-DU1, příklad a), 25.3.2024
// Autor: Dinara Garipova, FIT
// Přeloženo: gcc 11.4

#ifndef ERROR_H
#define ERROR_H

#include <stdarg.h>

/* Deklarace funkcí */
void warning(const char *fmt, ...);
void error_exit(const char *fmt, ...);

#endif //ERROR_H