#include <string>
using namespace std;

string longestPalindrome(string s) {
	int start = 0, maxLength = 1;
	int n = s.size();
	if (n < 2) return s;
	
	for (int i = 0; i < n; ++i) {
		int left = i, right = i;
		while (right < n - 1 && s[right] == s[right + 1]) right++;
		i = right;
		while (left > 0 && right < n - 1 && s[left - 1] == s[right + 1]) {
			left--;
			right++;
		}
		int length = right - left + 1;
		if (length > maxLength) {
			start = left;
			maxLength = length;
		}
	}
	return s.substr(start, maxLength);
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