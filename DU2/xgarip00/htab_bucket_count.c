// htab_bucket_count.c
// Solution to IJC-DU2, exercise b), 24.04.2024
// Author: Dinara Garipova, FIT
// Compiled with: gcc 11.4.0

#include <stdio.h>
#include "htab.h"
#include "htab_structures.h"
#include <assert.h>

// Function to return the number of buckets in the hash table.
// Returns: size_t, the number of buckets.
size_t htab_bucket_count(const htab_t * t) {
    assert(t != NULL); // Asserts that the hash table pointer is not NULL.
    return t->arr_size; // Returns the size of the array, which corresponds to the number of buckets.
}
