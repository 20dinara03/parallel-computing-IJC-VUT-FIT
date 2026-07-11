// htab_hash_function.c
// Solution to IJC-DU2, exercise b), 24.04.2024
// Author: Dinara Garipova, FIT
// Compiled with: gcc 11.4.0

#include <string.h>
#include <stdlib.h>
#include "htab.h"
#include <stdint.h>

// Function to compute the hash value of a string.
size_t htab_hash_function(htab_key_t str) {
    uint32_t h = 0; // Initialize the hash value.
    const unsigned char *p; // Pointer to iterate over the characters of the string.
    
    // Iterate over each character of the string until the null terminator.
    for (p = (const unsigned char *)str; *p != '\0'; p++) {
        h = 65599 * h + *p; // Update the hash value using the djb2 algorithm.
    }
    
    return h; // Return the computed hash value.
}
