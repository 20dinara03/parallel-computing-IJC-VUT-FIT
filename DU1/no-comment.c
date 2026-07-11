/**
 * no-comment.c
 * Řešení IJC-DU1, příklad a), 25.3.2024
 * Autor: Dinara Garipova, FIT
 * Přeloženo: gcc 11.4
**/

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "error.h"

/***/

// Stavový automat pro detekci komentářů a řetězců
enum State {
    NORMAL,
    IN_LINE_COMMENT,
    IN_BLOCK_COMMENT,
    IN_STRING,
    IN_ESCAPE
};

int main(int argc, char *argv[]) {
    FILE *input = stdin; // Inicializace vstupních proměnných

    // Otevření vstupního souboru, pokud je zadán v argumentech příkazového řádku
    if (argc == 2) {
        input = fopen(argv[1], "r");
        if (!input) {
            error_exit("Cannot open input file '%s'", argv[1]);
        }
    } else if (argc > 2) {
        error_exit("Usage: %s [input_file]", argv[0]);
    }

    // Stav automatu pro detekci komentářů a řetězců
    int c;
    enum State state = NORMAL;
    while ((c = fgetc(input)) != EOF) {
        switch (state) {
            case NORMAL:
                if (c == '/') {
                    int next = fgetc(input);
                    if (next == '/') {
                        state = IN_LINE_COMMENT;
                    } else if (next == '*') {
                        state = IN_BLOCK_COMMENT;
                    } else {
                        putchar(c);
                        ungetc(next, input);
                    }
                } else if (c == '"') {
                    state = IN_STRING;
                    putchar(c);
                } else {
                    putchar(c);
                }
                break;
            case IN_LINE_COMMENT:
                if (c == '\n') {
                    putchar(c);
                    state = NORMAL;
                }
                break;
            case IN_BLOCK_COMMENT:
                if (c == '*') {
                    int next = fgetc(input);
                    if (next == '/') {
                        state = NORMAL;
                    } else {
                        ungetc(next, input);
                    }
                }
                break;
            case IN_STRING:
                putchar(c);
                if (c == '"') {
                    state = NORMAL;
                } else if (c == '\\') {
                    state = IN_ESCAPE;
                }
                break;
            case IN_ESCAPE:
                putchar(c);
                state = IN_STRING;
                break;
        }
    }

    // Zavření souboru, pokud byl otevřen
    if (argc == 2) {
        fclose(input);
    }

    return 0;
}
