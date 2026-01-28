#include <string>
#include <vector>
using namespace std;

string longestPalindrome(string s) {
    int n = s.size();
    if (n < 2) return s;

    vector<vector<bool>> dp(n, vector<bool>(n, false));
    int start = 0, maxLen = 1;

    // Every single character is a palindrome
    for (int i = 0; i < n; i++) {
        dp[i][i] = true;
    }

    // Check substrings of length 2
    for (int i = 0; i < n - 1; i++) {
        if (s[i] == s[i + 1]) {
            dp[i][i + 1] = true;
            start = i;
            maxLen = 2;
        }
    }

    // Check substrings of length >= 3
    for (int len = 3; len <= n; len++) {
        for (int i = 0; i <= n - len; i++) {
            int j = i + len - 1;
            if (s[i] == s[j] && dp[i + 1][j - 1]) {
                dp[i][j] = true;
                if (len > maxLen) {
                    start = i;
                    maxLen = len;
                }
            }
        }
    }

    return s.substr(start, maxLen);
}


#include "assert.hpp"

int main() {
    {
        string s = "babad";
        ASSERT_EQ(longestPalindrome(s), "bab");
    }
    {
        string s = "cbbd";
        ASSERT_EQ(longestPalindrome(s), "bb");
    }
    {
        string s = "a";
        ASSERT_EQ(longestPalindrome(s), "a");
    }
    {
        string s = "ac";
        ASSERT_EQ(longestPalindrome(s), "a");
    }
    {
        string s = "aaaa";
        ASSERT_EQ(longestPalindrome(s), "aaaa");
    }
    {
        string s = "abcda";
        ASSERT_EQ(longestPalindrome(s), "a");
    }
    return 0;
}