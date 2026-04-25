#include <unordered_map>
using namespace std;

unordered_map<int, int> dp;

int climbStairs(int n) {
    if (n<3) return n;
    if (dp.contains(n)) return dp[n];
    dp[n] = climbStairs(n-1) + climbStairs(n-2); 
    return dp[n];
}

#include "0070.hpp"