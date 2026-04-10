#include <string>
#include <vector>
#include <algorithm>
using namespace std;

int minDistance(string word1, string word2) {
    int n = word1.length();
    int m = word2.length();
    vector<vector<int>> dp(n+1, vector<int>(m+1, 0));

    for (int j=0; j<=m; j++) dp[0][j] = j;
    for (int i=0; i<=n; i++) dp[i][0] = i;

    for (int i=1; i<=n; i++) {
        for (int j=1; j<=m; j++) {
            if (word1[i-1]==word2[j-1]) {
                dp[i][j] = dp[i-1][j-1];
            } else {
                dp[i][j] = min({dp[i-1][j-1], dp[i][j-1], dp[i-1][j]}) +1;
            }
        }
    }

    return dp.back().back();
}

#include "assert.hpp"

int main() {
    string word1, word2;

    word1 = "horse";
    word2 = "ros";
    ASSERT_EQ(minDistance(word1, word2), 3);

    word1 = "intention";
    word2 = "execution";
    ASSERT_EQ(minDistance(word1, word2), 5);
}