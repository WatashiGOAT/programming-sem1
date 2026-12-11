#include <stddef.h>
#include <stdio.h>

/* Removes zero values in place and updates the number of retained elements. */
static int remove_zeros(int *buffer, size_t *length)
{
    int *read_ptr;
    int *write_ptr;
    int *end_ptr;

    if (length == NULL) {
        return 1;
    }
    if (*length == 0U) {
        return 0;
    }
    if (buffer == NULL) {
        return 1;
    }

    read_ptr = buffer;
    write_ptr = buffer;
    end_ptr = buffer + *length;

    while (read_ptr < end_ptr) {
        if (*read_ptr != 0) {
            *write_ptr = *read_ptr;
            ++write_ptr;
        }
        ++read_ptr;
    }

    *length = (size_t)(write_ptr - buffer);
    return 0;
}

static void print_values(const int *values, size_t length)
{
    const int *current = values;
    const int *end = values + length;

    putchar('[');
    while (current < end) {
        printf("%s%d", current == values ? "" : ", ", *current);
        ++current;
    }
    puts("]");
}

int main(void)
{
    int values[] = {7, 0, -3, 0, 5, 0, 2};
    size_t length = sizeof values / sizeof *values;

    printf("Before: ");
    print_values(values, length);

    if (remove_zeros(values, &length) != 0) {
        fputs("Invalid buffer or length pointer.\n", stderr);
        return 1;
    }

    printf("After:  ");
    print_values(values, length);
    printf("New length: %zu\n", length);
    return 0;
}
