#include <string>
#include <vector>
using namespace std;

bool isInterleave(string s1, string s2, string s3) {
    if (s1.length()+s2.length()!=s3.length()) return false;
    vector<vector<int>> dp(s1.length()+1, vector<int>(s1.length()+1, 0));
    dp[0][0] = true;

    for (int i=0; i<dp.size(); i++) {
        for (int j=0; j<dp[i].size(); j++) {
            if (i>0 and dp[i-1][j] and s1[i-1]==s3[i+j-1]) {
                dp[i][j] = true;
            }
            if (j>0 and dp[i][j-1] and s2[j-1]==s3[i+j-1]) {
                dp[i][j] = true;
            }
        }
    }

    return dp.back().back();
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