#include <vector>
#include <functional>
using namespace std;

int maximalSquare(vector<vector<char>>& matrix) {    
    int rows = matrix.size();
    int cols = matrix[0].size();
    vector<vector<int>> dp(rows + 1, vector<int>(cols + 1, 0));
    int maxSide = 0;
    
    for (int i = 1; i <= rows; ++i) {
        for (int j = 1; j <= cols; ++j) {
            if (matrix[i-1][j-1] == '1') {
                dp[i][j] = min({dp[i-1][j], dp[i][j-1], dp[i-1][j-1]}) + 1;
                maxSide = max(maxSide, dp[i][j]);
            }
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