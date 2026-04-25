#include <string>
using namespace std;

int lengthOfLastWord(string s) {
    int length = 0;
    int i = s.length() - 1;

    // Skip trailing spaces
    while (i >= 0 && s[i] == ' ') i--;

    // Count the last word
    while (i >= 0 && s[i] != ' ') {
        length++;
        i--;
    }

    return length;
}

#include "assert.hpp"

int main() {
	ASSERT_EQ(lengthOfLastWord("Hello World"), 5);
	ASSERT_EQ(lengthOfLastWord("   fly me   to   the moon  "), 4);
	ASSERT_EQ(lengthOfLastWord("luffy is still joyboy"), 6);
	ASSERT_EQ(lengthOfLastWord("a"), 1);
	ASSERT_EQ(lengthOfLastWord("a "), 1);
	ASSERT_EQ(lengthOfLastWord(" "), 0);
}