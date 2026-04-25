int totalNQueens(int n, int row =0, int cols =0, int diag1 =0, int diag2 =0){
    if (row == n) return 1;
    int count = 0;
    int available = ((1 << n) - 1) & ~(cols | diag1 | diag2);
    while (available) {
        int pos = available & -available;
        available -= pos;
        count += totalNQueens(n, row + 1,
                        cols | pos,
                        (diag1 | pos) << 1,
                        (diag2 | pos) >> 1);
    }
    return count;
}

#include "assert.hpp"

int main() {
    ASSERT_EQ(totalNQueens(4), 2);
    ASSERT_EQ(totalNQueens(1), 1);
}