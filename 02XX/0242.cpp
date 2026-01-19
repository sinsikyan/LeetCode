#include <string>
using namespace std;

bool isAnagram(string s, string t) {
	int count[26] = {0};
	
	// Count the frequency of characters in string s
	for (char x : s) {
		count[x - 'a']++;
	}
	
	// Decrement the frequency of characters in string t
	for (char x : t) {
		count[x - 'a']--;
	}
	
	// Check if any character has non-zero frequency
	for (int val : count) {
		if (val != 0) {
			return false;
		}
	}
	
	return true;
}

#include "assert.hpp"

int main() {
    ASSERT_TRUE(isAnagram("anagram", "nagaram"));
    ASSERT_FALSE(isAnagram("rat", "car"));
    ASSERT_TRUE(isAnagram("listen", "silent"));
    ASSERT_FALSE(isAnagram("hello", "world"));
    return 0;
}