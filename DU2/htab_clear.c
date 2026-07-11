// htab_clear.c
// Solution to IJC-DU2, exercise b), 24.04.2024
// Author: Garipova Dinara, FIT
// Compiled with: gcc 11.4.0

#include <stdio.h>
#include <stdlib.h>
#include "htab.h"
#include "htab_structures.h"
#include <string.h>
#include <assert.h>

// Function to clear all items from the hash table.
void htab_clear(htab_t *t) {
    assert(t != NULL); // Asserts that the hash table pointer is not NULL.

    // Loop through all buckets in the hash table.
    for (size_t i = 0; i < t->arr_size; i++) {
        struct htab_item *ptr = t->arr_ptr[i]; // Get the pointer to the first item in the bucket.
        
        // Traverse through the linked list of items in the bucket.
        while (ptr != NULL) {
            struct htab_item *tmp = ptr; // Store the current item pointer.
            char *key_copy = malloc(strlen(ptr->pair.key) + 1); // Allocate memory for a copy of the key.
            if (key_copy == NULL) { // Check if memory allocation failed.
                fprintf(stderr, "Memory allocation failed.\n");
                exit(EXIT_FAILURE);
            }
            strcpy(key_copy, ptr->pair.key); // Copy the key to the new memory location.
            free((void *)tmp->pair.key); // Free the original key memory.
            tmp->pair.key = key_copy; // Update the item's key pointer to point to the new memory location.
            free(tmp); // Free the item memory.
            ptr = ptr->next; // Move to the next item in the linked list.
        }
    }
    t->size = 0; // Reset the size of the hash table.
}
