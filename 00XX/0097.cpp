#include <string>
#include <vector>
using namespace std;

bool isInterleave(string s1, string s2, string s3) {
    vector<vector<bool>> dp(s1.length()+1, vector<bool>(s2.length()+1, false));

    for(int i=0; i<s1.length(); i++) {
        bool match = (s1[i] == s3[i]) or (s2[i] == s3[i]);
        dp[i][0] = match and (i==0 or dp[i-1][0]);
    }
    for(int i=0; i<s2.length(); i++) {
        bool match = (s1[i] == s3[i]) or (s2[i] == s3[i]);
        dp[0][i] = match and (i==0 or dp[0][i-1]);
    }
    //dp[0][0] = s1[0]==s3[0] or s2[0]==s3[0];

    for (int i=0; i<dp.size(); i++) {
        for (int j=0; j<dp[i].size(); j++) {
            bool cans1 = (j==0 or dp[i][j-1]) and s1[i]==s3[i+j];
            bool cans2 = (i==0 or dp[i-1][j]) and s2[j]==s3[i+j];
            dp[i][j] = cans1 or cans2;
        }
    }

    return dp[s1.length()+1][s2.length()] or dp[s1.length()][s2.length()+1];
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