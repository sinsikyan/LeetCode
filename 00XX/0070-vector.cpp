#include <vector>
using namespace std;

int climbStairs(int n) {
    vector<int> dp = {0, 1, 2};
    for (int i=3; i<=n; i++) {
        dp.push_back(dp[i-1] + dp[i-2]);
    }
    return dp[n];
}

#include "assert.hpp"

int main() {
    ASSERT_EQ(climbStairs(45), 1836311903);
}