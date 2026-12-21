#include "test.h"
#include "solution.c"

int main(void) {
    EXPECT_INT_EQ(uniquePaths(3, 7), 28);
    EXPECT_INT_EQ(uniquePaths(3, 2), 3);
    EXPECT_INT_EQ(uniquePaths(80, 2), 80);

    TEST_REPORT();
}
