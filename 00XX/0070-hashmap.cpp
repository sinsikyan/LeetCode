#include <unordered_map>
using namespace std;

unordered_map<int, int> dp;

int climbStairs(int n) {
    if (n<3) return n;
    if (dp.contains(n)) return dp[n];
    dp[n] = climbStairs(n-1) + climbStairs(n-2); 
    return dp[n];
}

#include "assert.hpp"

int main() {
    ASSERT_EQ(climbStairs(45), 1836311903);
}