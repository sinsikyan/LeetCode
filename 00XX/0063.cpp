#include <vector>
using namespace std;

int uniquePathsWithObstacles(vector<vector<int>>& obstacleGrid) {
    int m = obstacleGrid.size(), n = obstacleGrid[0].size();
    vector<int> dp(n, 0);
    dp[0] = (obstacleGrid[0][0] == 0);

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (obstacleGrid[i][j] == 1) {
                dp[j] = 0;
            } else if (j > 0) {
                dp[j] += dp[j-1];
            }
        }
    }
    return dp[n-1];
}


#include "assert.hpp"

int main() {
    vector<vector<int>> obstacleGrid;

    obstacleGrid = {{0,0,0},{0,1,0},{0,0,0}};
    ASSERT_EQ(uniquePathsWithObstacles(obstacleGrid), 2);

    obstacleGrid = {{0,1},{0,0}};
    ASSERT_EQ(uniquePathsWithObstacles(obstacleGrid), 1);

    obstacleGrid = {{0,0},{0,1}};
    ASSERT_EQ(uniquePathsWithObstacles(obstacleGrid), 0);

    obstacleGrid = {{0,1},{1,0}};
    ASSERT_EQ(uniquePathsWithObstacles(obstacleGrid), 0);

    obstacleGrid = {{1,0},{0,0}};
    ASSERT_EQ(uniquePathsWithObstacles(obstacleGrid), 0);
}