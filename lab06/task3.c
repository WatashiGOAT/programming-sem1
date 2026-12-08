#include <stdio.h>
#include <stdlib.h>

void free_grid(int ***grid, int x_dim, int y_dim) {
    if (grid == NULL) return;
    for (int i = 0; i < x_dim; i++) {
        if (grid[i] != NULL) {
            for (int j = 0; j < y_dim; j++) {
                free(grid[i][j]);
                grid[i][j] = NULL;
            }
            free(grid[i]);
            grid[i] = NULL;
        }
    }
    free(grid);
}

int main(void) {
    int x = 2, y = 3, z = 4;

    int ***grid = (int ***)malloc((size_t)x * sizeof(int **));
    if (grid == NULL) {
        fprintf(stderr, "Critical Error: failed to allocate X pointers.\n");
        return 1;
    }

    for (int i = 0; i < x; i++) {
        grid[i] = (int **)malloc((size_t)y * sizeof(int *));
        if (grid[i] == NULL) {
            fprintf(stderr, "Critical Error: failed to allocate Y pointers at layer %d.\n", i);
            free_grid(grid, i, y);
            return 1;
        }
        for (int j = 0; j < y; j++) {
            grid[i][j] = (int *)malloc((size_t)z * sizeof(int));
            if (grid[i][j] == NULL) {
                fprintf(stderr, "Critical Error: failed to allocate Z row at [%d][%d].\n", i, j);
                free_grid(grid, i + 1, j);
                return 1;
            }
        }
    }

    int val = 1;
    for (int i = 0; i < x; i++) {
        for (int j = 0; j < y; j++) {
            for (int k = 0; k < z; k++) {
                grid[i][j][k] = val++;
            }
        }
    }

    printf("3D Grid (%dx%dx%d) initialized:\n", x, y, z);
    for (int i = 0; i < x; i++) {
        printf("Layer X=%d:\n", i);
        for (int j = 0; j < y; j++) {
            for (int k = 0; k < z; k++) {
                printf("%3d ", grid[i][j][k]);
            }
            printf("\n");
        }
    }

    /* Free allocated 3D grid memory and reset pointer */
    free_grid(grid, x, y);
    grid = NULL;

    printf("Memory successfully cleaned up.\n");
    return 0;
}