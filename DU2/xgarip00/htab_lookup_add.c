// htab_lookup_add.c
// Solution to IJC-DU2, exercise b), 24.04.2024
// Author: Dinara Garipova, FIT
// Compiled with: gcc 11.4.0

#include <stdlib.h>
#include "htab.h"
#include "htab_structures.h"
#include <assert.h>
#include <string.h>

// Function to allocate memory and duplicate a string.
char *strdup(const char *c) {
    char *dup = malloc(strlen(c) + 1); // Allocate memory for the duplicated string.
    if (dup != NULL)
        strcpy(dup, c); // Copy the string if memory allocation was successful.
    return dup; // Return the duplicated string.
}

// Function to lookup or add an item with a specified key to the hash table.
// Returns: Pointer to the found or added item's pair, or NULL if memory allocation failed.
htab_pair_t * htab_lookup_add(htab_t * t, htab_key_t key) {
    assert(t != NULL); // Asserts that the hash table pointer is not NULL.
    assert(key != NULL); // Asserts that the key is not NULL.

    htab_pair_t *tmp = htab_find(t, key); // Find the item with the specified key.
    if (tmp == NULL) { // If the item was not found, add a new item.
        struct htab_item *new = malloc(sizeof(struct htab_item)); // Allocate memory for the new item.
        assert(new != NULL); // Asserts that memory allocation was successful.

        new->pair.key = strdup(key); // Duplicate the key string.
        if (new->pair.key == NULL) { // Check if memory allocation failed for the key.
            free(new); // Free the allocated memory for the new item.
            return NULL; // Return NULL to indicate failure.
        }

        new->pair.value = 1; // Initialize the value of the new item to 1.
        new->next = NULL; // Initialize the next pointer of the new item to NULL.

        size_t index = htab_hash_function(key) % t->arr_size; // Calculate the index of the bucket.
        new->next = t->arr_ptr[index]; // Insert the new item at the beginning of the bucket's linked list.
        t->arr_ptr[index] = new; // Update the pointer to the first item in the bucket.

        t->size++; // Increase the size of the hash table.

        return &new->pair; // Return a pointer to the added item's pair.
    } else { // If the item was found, increment its value.
        tmp->value++; // Increment the value of the found item.
    }
    return tmp; // Return a pointer to the found item's pair.
}
