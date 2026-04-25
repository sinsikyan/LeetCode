#include "assert.hpp"

int main() {
    ASSERT_TRUE(isInterleave("aabcc", "dbbca", "aadbbcbcac"));
    ASSERT_FALSE(isInterleave("aabcc", "dbbca", "aadbbbaccc"));
    ASSERT_TRUE(isInterleave("", "", ""));
    ASSERT_FALSE(isInterleave("", "", "a"));
    ASSERT_FALSE(isInterleave("x", "", "a"));
    ASSERT_FALSE(isInterleave("aaa", "bbb", "bbbbbb"));
}