// wordcount.c
// Solution to IJC-DU2, exercise b), 24.04.2024
// Author: Dinara Garipova, FIT
// Compiled with: gcc 11.4.0

#include <stdio.h>
#include <stdlib.h>
#include "htab.h"
#include "io.h"

#define MAX_WORD_LENGTH 127

// Function to print a key-value pair.
void print_pair(htab_pair_t *data) {
    printf("%s\t%d\n", data->key, data->value);
}

int main() {
    htab_t *table = htab_init(12500); // Initialize the hash table with an initial size of 12500.

    if (table == NULL) {
        fprintf(stderr, "Error: Failed to initialize the table.\n");
        return EXIT_FAILURE;
    }

    char word[MAX_WORD_LENGTH + 1]; // Buffer to store the read word.
    while (read_word(word, MAX_WORD_LENGTH, stdin) != EOF) { // Read words from stdin until EOF.
        htab_lookup_add(table, word); // Lookup or add the word to the hash table.
    }

    // Print all key-value pairs in the hash table.
    htab_for_each(table, print_pair);

    #ifdef STATISTICS
        htab_statistics(table); // Print statistics about the hash table.
    #endif

    htab_free(table); // Free the memory allocated for the hash table.

    return EXIT_SUCCESS;
}
