#include <string>
#include <vector>
using namespace std;

bool wordMatch(string& s, int start,  string& word) {
    if (start+word.length() > s.length()) return false;
    for (int i=0; i<word.length(); i++) {
        if (s[i+start]!=word[i]) return false;
    }
    return true;
}

bool wordBreak(string& s, vector<string>& wordDict, int start, vector<bool>& dp) {
    if (dp[start] == false) return false;

    for (string& word : wordDict) {
        if (wordMatch(s, start, word)) {
            if (start+word.length() == s.length()) return true;
            if (wordBreak(s, wordDict, start+word.length(), dp)) return true;
        }
    }
    dp[start] = false;
    return false;
}

bool wordBreak(string& s, vector<string>& wordDict) {
    vector<bool> dp(s.length(), true);
    wordBreak(s, wordDict, 0, dp);
    return dp[0];
}

#include "assert.hpp"

int main() {
    string s;
    vector<string> wordDict;

    s = "leetcode";
    wordDict = {"leet", "code"};
    ASSERT_TRUE(wordBreak(s, wordDict));

    s = "applepenapple";
    wordDict = {"apple","pen"};
    ASSERT_TRUE(wordBreak(s, wordDict));

    s = "catsando";
    wordDict = {"cats","dog","sand","and","cat"};
    ASSERT_FALSE(wordBreak(s, wordDict));
}