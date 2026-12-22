// 48. Rotate Image
// https://leetcode.com/problems/rotate-image/

#include <stdint.h>

/**
 * Solved by Googling "matrix rotation" and translating the AI Google
 * result into C
 */
void rotate(int **matrix, int matrixSize, int *matrixColSize) {
    /*
     * Example:
     * 1  2  3
     * 4  5  6
     * 7  8  9
     *
     * transpose, rows become columns =>
     *
     * 1  4  7
     * 2  5  8
     * 3  6  9
     *
     * reverse each row =>
     *
     * 7  4  1
     * 8  5  2
     * 9  6  3
     */

    // silences --Wunused-parameter
    (void)matrixColSize;

    // transpose
    for (int y = 0; y < matrixSize; y++) {
        for (int x = y; x < matrixSize; x++) {
            int tmp = matrix[y][x];
            matrix[y][x] = matrix[x][y];
            matrix[x][y] = tmp;
        }
    }

    // reverse
    for (int y = 0; y < matrixSize; y++) {
        for (int x = 0; x < matrixSize / 2; x++) {
            int tmp = matrix[y][x];
            matrix[y][x] = matrix[y][matrixSize - 1 - x];
            matrix[y][matrixSize - 1 - x] = tmp;
        }
    }
}
