// htab_statistics.c
// Solution to IJC-DU2, exercise b), 24.04.2024
// Author: Dinara Garipova, FIT
// Compiled with: gcc 11.4.0

#include <stdio.h>
#include "htab.h"
#include "htab_structures.h"
#include <assert.h>

// Function to print statistics about the hash table.
void htab_statistics(const htab_t *t) {
    assert(t != NULL); // Asserts that the hash table pointer is not NULL.

    size_t min = t->size; // Initialize the minimum count of items per bucket to the size of the hash table.
    size_t max = 0; // Initialize the maximum count of items per bucket to 0.
    size_t sum = 0; // Initialize the sum of counts of items per bucket to 0.

    // Iterate over all buckets in the hash table.
    for (size_t i = 0; i < t->arr_size; i++) {
        size_t count = 0; // Initialize the count of items in the current bucket to 0.
        struct htab_item *ptr = t->arr_ptr[i]; // Get the pointer to the first item in the current bucket.

        // Traverse through the linked list of items in the current bucket.
        while (ptr != NULL) {
            count++; // Increment the count of items.
            ptr = ptr->next; // Move to the next item in the linked list.
        }

        // Update the minimum and maximum counts of items per bucket.
        min = count < min ? count : min;
        max = count > max ? count : max;

        sum += count; // Add the count of items in the current bucket to the sum.
    }

    // Print the calculated statistics.
    fprintf(stderr, "Min: %zu, Max: %zu, Avg: %.2f\n", min, max, (double)sum / t->size);
}
