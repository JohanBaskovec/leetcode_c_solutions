// 62. Unique Paths
// https://leetcode.com/problems/unique-paths/

/*
 * How I solved it:
 * 1) drew a 7*3 grid (in ASCII) and stared at it for a while. S is the start
 * end E is the end.
 *
 *  Soooooo
 *  ooooooo
 *  ooooooE
 *
 * 2) Realized you can count the number of available paths from the bottom right
 * cell (where there's only 1): cells vertically and horizontally (on the last
 * line and column) only have 1 path, adjacent cells have {number of paths of
 * the cell at the bottom} + {number of paths of the cell to the right} paths
 * (for example, cell at x=4,y=0 has 10 paths because cells bellow and to the
 * right have 4 and 6 paths). Looks like this this for a 6*5 grid:
 *
 *  126 70 35 15 5 1
 *  56  35 20 10 4 1
 *  21  15 10 6  3 1
 *  6   5  4  3  2 1
 *  1   1  1  1  1 1
 *
 * 3) I thought it looked like Pascal's triangle, so I googled it
 * https://en.wikipedia.org/wiki/Pascal%27s_triangle and realized it's exactly
 * Pascal's Triangle but upside down and tilted.
 *
 * The formula to find a cell's value in Pascal's triangle is n!/(k!(n-k)!)
 * (thanks Wikipedia and
 * https://www.calculatorsoup.com/calculators/discretemathematics/pascals-triangle.php)
 * where n is the row and k is the column (both start from 0)
 *
 * We need to convert the row and column of the problem grid to Pascal's
 * Triangle's to be able to use the formula.
 *
 * The 15 in the 6x5 grid at x=1;y=2 is at x=4;y=6 in Pascal's Triangle.
 *
 * The row in the triangle is: width - x - 1 + height - y - 1
 *
 * The column is height - 1
 *
 * (found by starring at the problem and using logic)
 *
 * Therefore, finally: to solve the problem we want to find the number in the
 * cell at x=0;y=0, so we return the cell's value in Pascal Triangle at
 * x=width+height-2 ; y=height-1.
 *
 * 4) n!/(k!(n-k)!) uses factorial, which grow very large (21! doesn't fit in a
 * 64 bit integer), so we have to do this
 * https://codeforces.com/blog/entry/55311 (thanks Google's AI result!)
 */

#include <math.h>
#include <stdint.h>
#include <stdio.h>

int64_t factorial(int n) {
    if (n < 0) {
        return 0;
    }

    int64_t result = 1;

    for (int i = 2; i <= n; i++) {
        result *= i;
    }

    return result;
}

#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#define MAX(a, b) (((a) > (b)) ? (a) : (b))

int64_t binomialCoefficient(int n, int k) {
    if (k < 0 || k > n) {
        return 0;
    }
    if (k == 0 || k == n) {
        return 1;
    }
    k = MIN(k, n - k);
    int64_t c = 1;
    for (int i = 0; i < k; i++) {
        c = c * (n - i) / (i + 1);
    }

    return c;
}

/**
 * m is height, n is width
 */
int uniquePaths(int m, int n) {
    if (m <= 0 || n <= 0) {
        return 0;
    }
    /*
     * binomial coefficient (y x) = y!/(x!(y-x)!)
     */
    int y = m + n - 2;
    int x = m - 1;

    // avoid overflow, 21! doesn't fit in 64 bit, 33! doesn't fit in 128 bit
    if (y < 21 && x < 21) {
        int64_t facY = factorial(y);
        int64_t facX = factorial(x);
        int64_t facYMinusX = factorial(y - x);
        int64_t divider = facX * facYMinusX;

        // Make UndefinedBehaviorSanitizer happy
        if (divider <= 0) {
            return -1;
        }
        return facY / divider;
    } else {
        // binomial coefficient without overflowing (at least if y and x fit in
        // a int)
        return binomialCoefficient(y, x);
    }
}
