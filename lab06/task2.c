#include <stdio.h>
#include <stdlib.h>

int main(void) {
    size_t capacity = 4;
    size_t count = 0;

    int *buffer = (int *)malloc(capacity * sizeof(int));
    if (buffer == NULL) {
        fprintf(stderr, "Critical Error: initial malloc failed.\n");
        return 1;
    }

    printf("Enter integers (enter 0 to stop):\n");
    while (1) {
        int value;
        if (scanf("%d", &value) != 1) {
            fprintf(stderr, "Error: invalid input.\n");
            free(buffer);
            buffer = NULL;
            return 1;
        }

        if (value == 0) {
            break;
        }

        if (count == capacity) {
            size_t new_capacity = capacity * 2;
            int *temp = (int *)realloc(buffer, new_capacity * sizeof(int));
            if (temp == NULL) {
                fprintf(stderr, "Critical Error: realloc failed (out of memory).\n");
                free(buffer);
                buffer = NULL;
                return 1;
            }
            buffer = temp;
            capacity = new_capacity;
        }

        buffer[count++] = value;
    }

    printf("\nTotal elements stored: %zu (final capacity: %zu)\n", count, capacity);
    printf("Elements:\n");
    for (size_t i = 0; i < count; i++) {
        printf("%d ", buffer[i]);
    }
    printf("\n");

    free(buffer);
    buffer = NULL;

    return 0;
}