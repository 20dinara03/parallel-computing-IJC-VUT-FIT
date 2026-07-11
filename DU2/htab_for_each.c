// htab_for_each.c
// Solution to IJC-DU2, exercise b), 24.04.2024
// Author: Garipova Dinara, FIT
// Compiled with: gcc 11.4.0

#include "htab.h"
#include "htab_structures.h"

// Function to apply a function to each item in the hash table.
void htab_for_each(const htab_t *t, void (*f)(htab_pair_t *)) {
    // Loop through all buckets in the hash table.
    for (size_t i = 0; i < t->arr_size; i++) {
        // Loop through all items in the current bucket.
        for (htab_item_t *ptr = t->arr_ptr[i]; ptr != NULL; ptr = ptr->next) {
            f(&ptr->pair); // Apply the function to the current item's pair.
        }
    }
}
