#include <string>
using namespace std;

int lengthOfLastWord(string s) {
	int length = 0;
	
	for (int i = s.length() - 1; i >= 0; i--) {
		if (s[i] == ' ') {
			if (length == 0) {
				// Skip spaces until encountering the last word
				continue; 
			} else {
				// Stop counting when encountering the end of the last word
				break; 
			}
		} else {
			// Increment length for non-space characters
			length += 1; 
		}
	}
	
	return length;
}

#include "assert.hpp"

int main() {
    {
        ASSERT_EQ(lengthOfLastWord("Hello World"), 5);
        ASSERT_EQ(lengthOfLastWord("   fly me   to   the moon  "), 4);
        ASSERT_EQ(lengthOfLastWord("luffy is still joyboy"), 6);
        ASSERT_EQ(lengthOfLastWord("a"), 1);
        ASSERT_EQ(lengthOfLastWord("a "), 1);
        ASSERT_EQ(lengthOfLastWord(" "), 0);
    }
    return 0;
}