#include <vector>
#include <functional>
using namespace std;

int maximalSquare(vector<vector<char>>& matrix) {
    int m = matrix.size(), n = matrix[0].size();
    vector<int> dp(n+1, 0);
    int maxSide = 0, prev = 0; // prev = dp[i-1][j-1]
    
    for (int i = 1; i <= m; i++) {
        prev = 0;
        for (int j = 1; j <= n; j++) {
            int temp = dp[j]; // store old dp[i-1][j]
            if (matrix[i-1][j-1] == '1') {
                dp[j] = min({dp[j], dp[j-1], prev}) + 1;
                maxSide = max(maxSide, dp[j]);
            } else {
                dp[j] = 0;
            }
            prev = temp; // update diagonal
        }
    }
    return maxSide * maxSide;
}

#include "assert.hpp"

int main() {
    vector<vector<char>> matrix;

    matrix = {
        {'1','1','1','1','0'},
        {'1','1','1','1','0'},
        {'1','1','1','1','1'},
        {'1','1','1','1','1'},
        {'0','0','1','1','1'}
    };
    ASSERT_EQ(maximalSquare(matrix), 16);

    matrix = {
        {'1', '1', '1', '1'},
        {'1', '1', '1', '1'},
        {'1', '1', '1', '1'},
        {'1', '1', '1', '1'}
    };
    ASSERT_EQ(maximalSquare(matrix), 16);

    matrix = {
        {'1','0','1','0','0'},
        {'1','0','1','1','1'},
        {'1','1','1','1','1'},
        {'1','0','0','1','0'}
    };
    ASSERT_EQ(maximalSquare(matrix), 4);

    matrix = {
        {'0','1'},
        {'1','0'}
    };
    ASSERT_EQ(maximalSquare(matrix), 1);

    matrix = {{'0'}};
    ASSERT_EQ(maximalSquare(matrix), 0);

    matrix = {{'0','1'}};
    ASSERT_EQ(maximalSquare(matrix), 1);
}