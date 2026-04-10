#include <string>
#include <vector>
#include <algorithm>
using namespace std;

int minDistance(string word1, string word2) {
    int n = word1.length();
    int m = word2.length();
    
    // Only two rows needed: previous and current
    vector<int> prev(m+1, 0), curr(m+1, 0);

    // Base case: transforming empty word1 into word2
    for (int j=0; j<=m; j++) prev[j] = j;

    for (int i=1; i<=n; i++) {
        curr[0] = i; // base case for word2 being empty
        for (int j=1; j<=m; j++) {
            if (word1[i-1] == word2[j-1]) {
                curr[j] = prev[j-1]; // no operation needed
            } else {
                curr[j] = min({prev[j-1], prev[j], curr[j-1]}) + 1;
            }
        }
        prev = curr; // roll forward
    }

    return prev[m];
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