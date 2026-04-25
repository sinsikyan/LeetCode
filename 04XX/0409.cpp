#include <string>
#include <unordered_map>
using namespace std;

int longestPalindrome(string s) {
    unordered_map<char, int> counts;
    for (char c : s) counts[c]++;

    int result = 0;
    bool hasOdd = false;

    for (auto& [ch, cnt] : counts) {
        result += (cnt / 2) * 2; // use the even part
        if (cnt % 2 == 1) hasOdd = true;
    }

    if (hasOdd) result += 1; // one odd can sit in the center
    return result;
}


#include "assert.hpp"

int main() {
    ASSERT_EQ(longestPalindrome("abccccdd"), 7);
    ASSERT_EQ(longestPalindrome("a"), 1);
    ASSERT_EQ(longestPalindrome("bb"), 2);
}