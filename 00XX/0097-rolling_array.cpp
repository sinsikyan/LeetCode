#include <string>
#include <vector>
using namespace std;

bool isInterleave(string s1, string s2, string s3) {
    int n = s1.size(), m = s2.size();
    if (n + m != s3.size()) return false;

    vector<bool> dp(m + 1, false);
    dp[0] = true;

    for (int j = 1; j <= m; j++) {
        dp[j] = dp[j - 1] && (s2[j - 1] == s3[j - 1]);
    }

    for (int i = 1; i <= n; i++) {
        dp[0] = dp[0] && (s1[i - 1] == s3[i - 1]);
        for (int j = 1; j <= m; j++) {
            dp[j] = (dp[j] && s1[i - 1] == s3[i + j - 1]) ||
                    (dp[j - 1] && s2[j - 1] == s3[i + j - 1]);
        }
    }
    return dp[m];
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