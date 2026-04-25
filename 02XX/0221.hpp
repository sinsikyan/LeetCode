#include <vector>
#include <functional>
#include "assert.hpp"
using namespace std;

int maximalSquare(vector<vector<char>>& matrix);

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