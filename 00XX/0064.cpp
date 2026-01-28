#include <vector>
using namespace std;

int minPathSum(vector<vector<int>>& grid) {
    for (int i=1; i<grid[0].size(); i++) {
        grid[0][i] += grid[0][i-1];
    }
    
    for (int i=1; i<grid.size(); i++) {
        for (int j=0; j<grid[i].size(); j++) {
            int top = i-1>=0 ? grid[i-1][j] : __INT_MAX__;
            int left = j-1>=0 ? grid[i][j-1]: __INT_MAX__;
            grid[i][j] += min(top, left);
        }
    }
    return grid[grid.size()-1][grid.back().size()-1];
}

#include "assert.hpp"

int main() {
    vector<vector<int>> grid;
    
    grid = {{1,3,1},{1,5,1},{4,2,1}};
    ASSERT_EQ(minPathSum(grid), 7);

    grid = {{1,2,3},{4,5,6}};
    ASSERT_EQ(minPathSum(grid), 12);
}