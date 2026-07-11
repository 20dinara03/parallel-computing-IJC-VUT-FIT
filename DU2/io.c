// io.c
// Solution to IJC-DU2, exercise b), 24.04.2024
// Author: Dinara Garipova, FIT
// Compiled with: gcc 11.4.0

#include "io.h"

#include <stdio.h>
#include <ctype.h>

// Function to read a word from a file stream.
// Parameters:
//   - s: Buffer to store the read word.
//   - max: Maximum length of the word (including the null terminator).
//   - f: File stream to read from.
// Returns:
//   - Number of characters read (excluding the null terminator), or EOF if no characters are read.
int read_word(char *s, int max, FILE *f) {
    int c;
    int len = 0;

    // Skip leading whitespace characters.
    while ((c = fgetc(f)) != EOF && isspace(c))
        ;

    // Read characters until EOF or whitespace, or until the maximum length is reached.
    while (c != EOF && !isspace(c) && len < max - 1) {
        *s++ = c;
        len++;
        c = fgetc(f);
    }

    *s = '\0'; // Add null terminator to the end of the string.

    // If the maximum length is reached and there are more characters in the word,
    // skip the remaining characters and print a warning.
    if (len >= max - 1 && c != EOF && !isspace(c)) {
        while ((c = fgetc(f)) != EOF && !isspace(c))
            ;
        fprintf(stderr, "Warning: The word has been truncated.\n");
    }

    // Return the number of characters read (excluding the null terminator), or EOF if no characters are read.
    return len == 0 ? EOF : len;
}
