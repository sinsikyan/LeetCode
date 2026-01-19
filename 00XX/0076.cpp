#include <string>
#include <vector>
#include <climits>
using namespace std;

string minWindow(string s, string t) {
	if (s.empty() || t.empty() || s.length() < t.length()) return "";

	vector<int> map(128, 0);
	int count = t.length();
	int start = 0, end = 0, minLen = INT_MAX, startIndex = 0;
	
	for (char c : t) map[c]++;

	while (end < s.length()) {
		if (map[s[end++]]-- > 0) count--;

		while (count == 0) {
			if (end - start < minLen) {
				startIndex = start;
				minLen = end - start;
			}
			if (map[s[start++]]++ == 0) count++;
		}
	}

	return minLen == INT_MAX ? "" : s.substr(startIndex, minLen);
}

#include "assert.hpp"

int main() {
    ASSERT_EQ(minWindow("ADOBECODEBANC", "ABC"), "BANC");
    ASSERT_EQ(minWindow("a", "a"), "a");
    ASSERT_EQ(minWindow("a", "aa"), "");
    ASSERT_EQ(minWindow("aaflslflsldkalskaaa", "aaa"), "aaa");
    ASSERT_EQ(minWindow("ab", "A"), "");
    ASSERT_EQ(minWindow("bba", "ab"), "ba");

    return 0;
}