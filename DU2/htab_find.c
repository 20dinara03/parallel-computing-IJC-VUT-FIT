// htab_find.c
// Solution to IJC-DU2, exercise b), 24.04.2024
// Author: Dinara Garipova, FIT
// Compiled with: gcc 11.4.0

#include "htab.h"
#include <stdlib.h>
#include "htab_structures.h"
#include <assert.h>

// Function to find an item with a specified key in the hash table.
// Returns: Pointer to the found item's pair if found, NULL otherwise.
htab_pair_t * htab_find(const htab_t * t, htab_key_t key) {
    assert(t != NULL); // Asserts that the hash table pointer is not NULL.
    assert(key != NULL); // Asserts that the key is not NULL.

    size_t index = htab_hash_function(key) % t->arr_size; // Calculate the index of the bucket.

    htab_item_t *ptr = t->arr_ptr[index]; // Get the pointer to the first item in the bucket.
    
    // Traverse through the linked list of items in the bucket.
    while (ptr != NULL && (strcmp(ptr->pair.key, key) != 0)) {
        ptr = ptr->next; // Move to the next item in the linked list.
    }
    
    return &(ptr->pair); // Return a pointer to the found item's pair if found, NULL otherwise.
}
