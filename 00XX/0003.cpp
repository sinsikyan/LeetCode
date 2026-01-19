#include <string>
#include <vector>
#include <algorithm>
using namespace std;

int lengthOfLongestSubstring(string s) {
	int n = s.length();
	int maxLength = 0;
	vector<int> charIndex(128, -1);
	int left = 0;
	
	for (int right = 0; right < n; right++) {
		if (charIndex[s[right]] >= left) {
			left = charIndex[s[right]] + 1;
		}
		charIndex[s[right]] = right;
		maxLength = max(maxLength, right - left + 1);
	}
	
	return maxLength;
}

#include "assert.hpp"

int main() {
    ASSERT_EQ(lengthOfLongestSubstring("abcabcbb"), 3);
    ASSERT_EQ(lengthOfLongestSubstring("bbbbb"), 1);
    ASSERT_EQ(lengthOfLongestSubstring("pwwkew"), 3);
    ASSERT_EQ(lengthOfLongestSubstring(""), 0);
    ASSERT_EQ(lengthOfLongestSubstring("au"), 2);
    ASSERT_EQ(lengthOfLongestSubstring("dvdf"), 3);
    ASSERT_EQ(lengthOfLongestSubstring("anviaj"), 5);

    return 0;
}