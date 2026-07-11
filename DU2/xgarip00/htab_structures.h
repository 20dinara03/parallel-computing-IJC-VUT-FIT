// htab_structures.h
// Solution to IJC-DU2, exercise b), 24.04.2024
// Author: Dinara Garipova, FIT
// Compiled with: gcc 11.4.0

#ifndef __HTAB_STRUCTURES_H__
#define __HTAB_STRUCTURES_H__

#include "htab.h"

// Structure representing an item in the hash table.
typedef struct htab_item {
    struct htab_pair pair; // Pair of key and value.
    struct htab_item *next; // Pointer to the next item in the linked list.
} htab_item_t;

// Structure representing the hash table.
struct htab {
    size_t size; // Number of items in the hash table.
    size_t arr_size; // Size of the array of pointers to items.
    htab_item_t **arr_ptr; // Array of pointers to items.
};

#endif // __HTAB_STRUCTURES_H__
