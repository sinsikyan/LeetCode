#include "assert.hpp"

int minDistance(string word1, string word2);

int main() {
    string word1, word2;

    word1 = "horse";
    word2 = "ros";
    ASSERT_EQ(minDistance(word1, word2), 3);

    word1 = "intention";
    word2 = "execution";
    ASSERT_EQ(minDistance(word1, word2), 5);
}