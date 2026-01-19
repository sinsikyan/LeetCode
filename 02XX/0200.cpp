#include <vector>
#include <functional>
using namespace std;

int numIslands(vector<vector<char>>& grid) {
    int rows = grid.size();
    if (rows == 0) return 0;
    int cols = grid[0].size();
    int count = 0;

    // Recursive DFS function
    function<void(int,int)> dfs = [&](int r, int c) {
        // Base case: out of bounds or water
        if (r < 0 || r >= rows || c < 0 || c >= cols || grid[r][c] == '0')
            return;
        // Mark current cell as visited
        grid[r][c] = '0';
        // Explore neighbors
        dfs(r + 1, c);
        dfs(r - 1, c);
        dfs(r, c + 1);
        dfs(r, c - 1);
    };

    // Traverse the grid
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            if (grid[r][c] == '1') {
                ++count;
                dfs(r, c);
            }
        }
    }
    return count;
}

#include "assert.hpp"

int main() {
    {
        vector<vector<char>> grid = {
            {'1', '1', '0', '0', '0'},
            {'1', '1', '0', '0', '0'},
            {'0', '0', '1', '0', '0'},
            {'0', '0', '0', '1', '1'}
        };
        ASSERT_EQ(numIslands(grid), 3);
    }
    {
        vector<vector<char>> grid = {
            {'1', '1', '1'},
            {'0', '1', '0'},
            {'1', '1', '1'}
        };
        ASSERT_EQ(numIslands(grid), 1);
    }
    {
        vector<vector<char>> grid = {
            {'1', '0', '1', '1', '0', '1', '1'}
        };
        ASSERT_EQ(numIslands(grid), 3);
    }
    return 0;
}