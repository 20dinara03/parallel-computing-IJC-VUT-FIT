// tail.c
// Řešení IJC-DU2, příklad a), 24.04.2024
// Autor: Dinara Garipova (xgarip00), FIT
// Přeloženo: gcc 11.4.0

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define MAX_LINE_LENGTH 2048 // Implementation limit of line length

typedef struct Circular_buffer {
    char** buffer; // Array of pointers to lines
    int size; // Maximum capacity of the buffer
    int start; // Index of the first element in the buffer
    int end; // Index where the next element will be inserted
    int count; // Number of elements currently in the buffer
} Circular_buffer;

/**
 * @brief Creates a circular buffer with a specified size.
 * 
 * @param n Size of the circular buffer.
 * @return Pointer to the created circular buffer.
 */
Circular_buffer* cbuf_create(int n) {
    assert(n > 0);
    Circular_buffer* cb = (Circular_buffer *) malloc(sizeof(Circular_buffer));
    if (cb == NULL) {
        fprintf(stderr, "Error: Unable to allocate memory for circular buffer.\n");
        return NULL;
    }

    cb->buffer = (char **) malloc(n * sizeof(char *));
    if (cb->buffer == NULL) {
        fprintf(stderr, "Error: Unable to allocate memory for circular buffer data.\n");
        return NULL;
    }

    for (int i = 0; i < n; i++) {
        // Allocate memory for each line in the buffer
        cb->buffer[i] = malloc(MAX_LINE_LENGTH * sizeof(char));
        if (cb->buffer[i] == NULL) {
            fprintf(stderr, "Error: Unable to allocate memory for data rows.\n");
            exit(EXIT_FAILURE);
        }

        cb->buffer[i][0] = '\0'; // Initialize each line as an empty string
    }

    cb->size = n;
    cb->start = 0;
    cb->end = -1;
    cb->count = 0;

    return cb;
}

char *strcopy(const char *s) {
    if (s == NULL) {
        return NULL;
    }
    
    size_t len = 0;
    const char *p = s;
    while (*p++) {
        len++;
    }

    char *d = (char *)malloc((len + 1) * sizeof(char));
    if (d == NULL) {
        return NULL;
    }

    char *ptr = d;
    while (*s) {
        *ptr++ = *s++;
    }
    *ptr = '\0';

    return d;
    free(d);
}

/**
 * @brief Inserts a line into the circular buffer.
 * 
 * @param cb Pointer to the circular buffer.
 * @param line Line to be inserted.
 */
void cbuf_put(Circular_buffer *cb, char *line) {
    if (cb->count == cb->size) {
        free(cb->buffer[cb->start]);
        cb->start = (cb->start + 1) % cb->size;
        cb->count--;
    }
    cb->end = (cb->end + 1) % cb->size;
    cb->buffer[cb->end] = strcopy(line);
    cb->count++;
}

char *cb_get(Circular_buffer *cb, int index) {
    if (index < 0 || index >= cb->count) return NULL;
    return cb->buffer[(cb->start + index) % cb->size];
}

/**
 * @brief Retrieves a line from the circular buffer by index.
 * 
 * @param cb Pointer to the circular buffer.
 * @param index Index of the line to retrieve.
 * @return Pointer to the retrieved line.
 */
char *cbuf_get(Circular_buffer* cb, int index) {
    assert(cb != NULL);
    if (cb->count == 0) { // If buffer is empty, return NULL
        return NULL;
    }

    if (index < 0 || index >= cb->count) {
        return NULL; // If index is out of bounds, return NULL
    }
    return cb->buffer[(cb->start + index) % cb->size];
}

/**
 * @brief Frees memory allocated for the circular buffer.
 * 
 * @param cb Pointer to the circular buffer.
 */
void cbuf_free(Circular_buffer *cb) {
    for (int i = 0; i < cb->count; i++) 
    {
        int k = (cb->start + i) % cb->size;
        free(cb->buffer[k]);
    }

    free(cb->buffer); // Освобождаем массив указателей на строки
    free(cb); // Освобождаем сам буфер
}



/**
 * @brief Prints the last 'num_lines' lines from a file or stdin.
 * 
 * @param file Pointer to the file to read from.
 * @param num_lines Number of lines to print.
 */
void print_last_lines(FILE* file, int num_lines) {
    Circular_buffer* cb = cbuf_create(num_lines); // Create circular buffer
    char *current_line = malloc(MAX_LINE_LENGTH * sizeof(char)); // Allocate memory for line

    if (current_line == NULL) {
        fprintf(stderr, "Error: Unable to allocate memory for data line.\n");
        exit(EXIT_FAILURE);
    }

    // Read lines from file or stdin and insert into circular buffer
    while (fgets(current_line, MAX_LINE_LENGTH, file)) {
        if (strlen(current_line) > MAX_LINE_LENGTH - 1) {
            fprintf(stderr, "Warning: Line exceeds maximum length. Truncating.\n");
            current_line[MAX_LINE_LENGTH - 1] = '\0'; // Truncate line if too long
        }
        cbuf_put(cb, current_line); // Insert line into circular buffer
    }

    free(current_line);
    // Print the last 'num_lines' lines from the circular buffer
    for (int i = 0; i < num_lines; i++) {
        char* line = cbuf_get(cb, i);
        if (line != NULL) {
            printf("%s", line); // Print line if not NULL
        }
    }
    printf("\n");
    cbuf_free(cb); // Free memory allocated for the circular buffer
}

/**
 * @brief Main function, entry point of the program.
 * 
 * @param argc Number of command-line arguments.
 * @param argv Array of command-line argument strings.
 * @return int Exit status of the program.
 */
int main(int argc, char* argv[]) {
    FILE* file;
    int num_lines = 10; // Default number of lines to print

    // Parse command line arguments
    if (argc == 1) {
        print_last_lines(stdin, num_lines); // Print last lines from stdin
    } else if (argc == 2) {
        if (strcmp(argv[1], "-n") == 0) {
            fprintf(stderr, "Error: Missing argument after -n.\n");
            exit(EXIT_FAILURE);
        }
        file = fopen(argv[1], "r");
        if (file == NULL) {
            fprintf(stderr, "Error: Unable to open file %s.\n", argv[1]);
            exit(EXIT_FAILURE);
        }
        print_last_lines(file, num_lines); // Print last lines from file
        fclose(file);
    } else if (argc == 3) {
        if (strcmp(argv[1], "-n") != 0) {
            fprintf(stderr, "Error: Invalid argument %s.\n", argv[1]);
            exit(EXIT_FAILURE);
        }
        num_lines = atoi(argv[2]);
        if (num_lines <= 0) {
            fprintf(stderr, "Error: Invalid number of lines %s.\n", argv[2]);
            exit(EXIT_FAILURE);
        }
        print_last_lines(stdin, num_lines); // Print last 'num_lines' from stdin
    } else if (argc == 4) {
        if (strcmp(argv[1], "-n") != 0) {
            fprintf(stderr, "Error: Invalid argument %s.\n", argv[1]);
            exit(EXIT_FAILURE);
        }
        num_lines = atoi(argv[2]);
        if (num_lines <= 0) {
            fprintf(stderr, "Error: Invalid number of lines %s.\n", argv[2]);
            exit(EXIT_FAILURE);
        }
        file = fopen(argv[3], "r");
        if (file == NULL) {
            fprintf(stderr, "Error: Unable to open file %s.\n", argv[3]);
            exit(EXIT_FAILURE);
        }
        print_last_lines(file, num_lines); // Print last 'num_lines' from file
        fclose(file);
    } else {
        fprintf(stderr, "Usage: %s [-n num_lines] [file]\n", argv[0]); // Print usage message
        exit(EXIT_FAILURE);
    }

    return 0; // Return success status
}
