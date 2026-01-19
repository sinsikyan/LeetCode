int solve(int row, int n, int cols, int diag1, int diag2) {
    if (row == n) return 1;
    int count = 0;
    int available = ((1 << n) - 1) & ~(cols | diag1 | diag2);
    while (available) {
        int pos = available & -available;
        available -= pos;
        count += solve(row + 1, n,
                        cols | pos,
                        (diag1 | pos) << 1,
                        (diag2 | pos) >> 1);
    }
    return count;
}

int totalNQueens(int n) {
    return solve(0, n, 0, 0, 0);
}

#include "assert.hpp"

int main() {
    ASSERT_EQ(totalNQueens(4), 2);
    ASSERT_EQ(totalNQueens(1), 1);
    return 0;
}