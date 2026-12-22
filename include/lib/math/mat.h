#ifndef LC_MAT
#define LC_MAT
#include <stdio.h>

void mat_print(int **matrix, int matrix_width, int matrix_height) {
    for (int y = 0; y < matrix_height; y++) {
        for (int x = 0; x < matrix_width; x++) {
            printf("%d, ", matrix[y][x]);
        }
        printf("\n");
    }
}

#endif
