// htab_size.c
// Solution to IJC-DU2, exercise b), 24.04.2024
// Author: Dinara Garipova, FIT
// Compiled with: gcc 11.4.0

#include <stdio.h>
#include "htab.h"
#include "htab_structures.h"
#include <assert.h>

// Function to return the number of items in the hash table.
// Returns: size_t, the number of items.
size_t htab_size(const htab_t * t) {
    assert(t != NULL); // Asserts that the hash table pointer is not NULL.
    return t->size; // Returns the size of the hash table.
}
