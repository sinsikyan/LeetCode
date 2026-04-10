#include <string>
#include <vector>
using namespace std;

bool isInterleave(string s1, string s2, string s3) {
    int n = s1.size(), m = s2.size();
    if (n + m != s3.size()) return false;

    vector<vector<bool>> dp(n + 1, vector<bool>(m + 1, false));
    dp[0][0] = true;

    for (int i = 0; i <= n; i++) {
        for (int j = 0; j <= m; j++) {
            if (i > 0 && s1[i - 1] == s3[i + j - 1] && dp[i - 1][j]) {
                dp[i][j] = true;
            }
            if (j > 0 && s2[j - 1] == s3[i + j - 1] && dp[i][j - 1]) {
                dp[i][j] = true;
            }
        }
    }
    return dp[n][m];
}


#include "assert.hpp"

int main() {
    ASSERT_TRUE(isInterleave("aabcc", "dbbca", "aadbbcbcac"));
    ASSERT_FALSE(isInterleave("aabcc", "dbbca", "aadbbbaccc"));
    ASSERT_TRUE(isInterleave("", "", ""));
    ASSERT_FALSE(isInterleave("", "", "a"));
    ASSERT_FALSE(isInterleave("x", "", "a"));
    ASSERT_FALSE(isInterleave("aaa", "bbb", "bbbbbb"));
}