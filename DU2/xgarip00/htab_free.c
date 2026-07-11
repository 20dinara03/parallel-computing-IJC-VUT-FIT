// htab_free.c
// Solution to IJC-DU2, exercise b), 24.04.2024
// Author: Dinara Garipova, FIT
// Compiled with: gcc 11.4.0

#include <stdlib.h>
#include "htab.h"
#include "htab_structures.h"
#include <assert.h>

// Function to free the memory allocated for the hash table and all its items.
void htab_free(htab_t *t) {
    assert(t != NULL); // Asserts that the hash table pointer is not NULL.
    htab_clear(t); // Clears all items from the hash table.
    free(t->arr_ptr); // Free the memory allocated for the array of pointers.
    free(t); // Free the memory allocated for the hash table structure.
}
