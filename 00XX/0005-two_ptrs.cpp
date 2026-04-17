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

#include "0005.hpp"