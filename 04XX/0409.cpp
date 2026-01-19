#include <string>
#include <unordered_map>
using namespace std;

int longestPalindrome(string s) {
    unordered_map<char, int> counts;
    for(char c: s){
        counts[c]++;
    }
    int totalEven =0, utilOdd =0;
    bool existOdd =false;
    for (const auto& pair : counts){
        if (pair.second%2 == 0) totalEven+=pair.second;
        else {
            existOdd =true;
            utilOdd += pair.second-1;
        }
    }
    return totalEven + utilOdd + (existOdd);
}

#include "assert.hpp"

int main() {
    {
        string s = "abccccdd";
        ASSERT_EQ(longestPalindrome(s), 7);
    }
    {
        string s = "a";
        ASSERT_EQ(longestPalindrome(s), 1);
    }
    {
        string s = "bb";
        ASSERT_EQ(longestPalindrome(s), 2);
    }
    return 0;
}