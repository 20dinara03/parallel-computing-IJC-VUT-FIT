// htab_erase.c
// Solution to IJC-DU2, exercise b), 24.04.2024
// Author: Garipova Dinara, FIT
// Compiled with: gcc 11.4.0

#include <stdio.h>
#include <stdlib.h>
#include "htab.h"
#include "htab_structures.h"
#include <assert.h>

// Function to erase an item with a specified key from the hash table.
// Returns: bool, indicating whether the item was successfully erased.
bool htab_erase(htab_t * t, htab_key_t key) {
    assert(t != NULL); // Asserts that the hash table pointer is not NULL.
    assert(key != NULL); // Asserts that the key is not NULL.

    htab_pair_t *ptr = htab_find(t, key); // Find the item with the specified key.
    if (ptr == NULL) // If the item was not found, return false.
        return false;

    size_t index = htab_hash_function(key) % t->arr_size; // Calculate the index of the bucket.

    htab_item_t *current = t->arr_ptr[index]; // Get the pointer to the first item in the bucket.
    htab_item_t *prev = NULL; // Pointer to the previous item in the linked list.

    // Traverse through the linked list of items in the bucket.
    for (; current != NULL; current = current->next) {
        if (strcmp(current->pair.key, key) == 0) { // If the current item's key matches the specified key.
            htab_item_t *tmp;
            if (prev == NULL) { // If the item to be erased is the first item in the linked list.
                tmp = t->arr_ptr[index]; // Store the pointer to the first item.
                t->arr_ptr[index] = t->arr_ptr[index]->next; // Update the pointer to skip the first item.
            } else { // If the item to be erased is not the first item in the linked list.
                tmp = current; // Store the pointer to the current item.
                prev->next = current->next; // Update the previous item's next pointer to skip the current item.
            }
            free((char *)tmp->pair.key); // Free the memory allocated for the key.
            free(tmp); // Free the memory allocated for the item.
            t->size--; // Decrease the size of the hash table.
            return true; // Return true to indicate successful erasure.
        }
        prev = current; // Move to the next item in the linked list.
    }
    return false; // Return false if the item was not found in the hash table.
}
