#include <string>
#include <vector>
#include "assert.hpp"
using namespace std;

string longestPalindrome(string s);

int main() {
    ASSERT_EQ(longestPalindrome("babad"), "bab");
    ASSERT_EQ(longestPalindrome("cbbd"), "bb");
    ASSERT_EQ(longestPalindrome("a"), "a");
    ASSERT_EQ(longestPalindrome("ac"), "a");
    ASSERT_EQ(longestPalindrome("aaaa"), "aaaa");
    ASSERT_EQ(longestPalindrome("abcda"), "a");
}