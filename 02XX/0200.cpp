#include <vector>
using namespace std;

void dfs(vector<vector<char>>& grid, int r, int c, int rows, int cols) {
    // Base case: out of bounds or water
    if (r < 0 || r >= rows || c < 0 || c >= cols || grid[r][c] == '0')
        return;

    // Mark current cell as visited
    grid[r][c] = '0';

    // Explore neighbors
    dfs(grid, r + 1, c, rows, cols);
    dfs(grid, r - 1, c, rows, cols);
    dfs(grid, r, c + 1, rows, cols);
    dfs(grid, r, c - 1, rows, cols);
}

int numIslands(vector<vector<char>>& grid) {
    int rows = grid.size();
    if (rows == 0) return 0;
    int cols = grid[0].size();
    int count = 0;

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            if (grid[r][c] == '1') {
                ++count;
                dfs(grid, r, c, rows, cols);
            }
        }
    }
    return count;
}

#include "assert.hpp"

int main() {
    vector<vector<char>> grid;
    
    grid = {
        {'1', '1', '0', '0', '0'},
        {'1', '1', '0', '0', '0'},
        {'0', '0', '1', '0', '0'},
        {'0', '0', '0', '1', '1'}
    };
    ASSERT_EQ(numIslands(grid), 3);

    grid = {
        {'1', '1', '1'},
        {'0', '1', '0'},
        {'1', '1', '1'}
    };
    ASSERT_EQ(numIslands(grid), 1);

    grid = {
        {'1', '0', '1', '1', '0', '1', '1'}
    };
    ASSERT_EQ(numIslands(grid), 3);
    
    return 0;
}