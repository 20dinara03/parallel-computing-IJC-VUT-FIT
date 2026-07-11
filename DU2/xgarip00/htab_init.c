// htab_init.c
// Solution to IJC-DU2, exercise b), 24.04.2024
// Author: Dinara Garipova, FIT
// Compiled with: gcc 11.4.0

#include <stdio.h>
#include <stdlib.h>
#include "htab_structures.h"
#include <assert.h>

// Function to initialize a new hash table with a specified size.
// Returns: Pointer to the initialized hash table.
htab_t* htab_init(size_t n) {
    assert(n > 0); // Asserts that the size of the hash table is greater than 0.

    // Allocate memory for the hash table structure.
    htab_t* tab = malloc(sizeof(htab_t) + sizeof(struct htab_item*) * n);
    if (tab == NULL) { // Check if memory allocation failed.
        fprintf(stderr,"Error: table allocation failed\n");
        return NULL;
    }

    // Allocate memory for the array of pointers to items.
    tab->arr_ptr = malloc(n * sizeof(htab_item_t*));
    if (tab->arr_ptr == NULL) { // Check if memory allocation failed.
        free(tab); // Free the allocated memory for the hash table structure.
        return NULL;
    }

    tab->size = 0; // Initialize the size of the hash table to 0.
    tab->arr_size = n; // Set the size of the array to the specified size.

    // Initialize all pointers in the array to NULL.
    for (size_t i = 0; i < n; i++)
        tab->arr_ptr[i] = NULL;

    return tab; // Return a pointer to the initialized hash table.
}
