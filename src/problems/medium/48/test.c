#include "test.h"
#include "solution.c"

int main(void) {
    int *mat1[] = {(int[]){1, 2, 3}, (int[]){4, 5, 6}, (int[]){7, 8, 9}};
    int *expected_mat1[] = {(int[]){7, 4, 1}, (int[]){8, 5, 2},
                            (int[]){9, 6, 3}};

    int columnSize[3] = {3, 3, 3};
    rotate(mat1, 3, columnSize);

    EXPECT_ARRAY_EQ(mat1[0], 3, expected_mat1[0], 3);
    EXPECT_ARRAY_EQ(mat1[1], 3, expected_mat1[1], 3);
    EXPECT_ARRAY_EQ(mat1[2], 3, expected_mat1[2], 3);

    TEST_REPORT();
}
