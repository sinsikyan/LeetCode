#include <string>
#include <vector>
using namespace std;

vector<string> fullJustify(vector<string>& words, int maxWidth) {
	vector<string> result;
	int i = 0, n = words.size();

	while (i < n) {
		int j = i + 1;
		int lineLength = words[i].size();

		// Try to pack as many words into this line
		while (j < n && lineLength + 1 + words[j].size() <= maxWidth) {
			lineLength += 1 + words[j].size(); // 1 space + word length
			++j;
		}

		int wordCount = j - i;
		int totalChars = 0;
		for (int k = i; k < j; ++k) totalChars += words[k].size();

		int spaceSlots = wordCount - 1;
		int totalSpaces = maxWidth - totalChars;
		string line;

		// Last line or only one word
		if (j == n || wordCount == 1) {
			for (int k = i; k < j; ++k) {
				line += words[k];
				if (k != j - 1) line += " ";
			}
			line += string(maxWidth - line.size(), ' ');
		} else {
			int spaceEach = totalSpaces / spaceSlots;
			int extra = totalSpaces % spaceSlots;
			for (int k = i; k < j; ++k) {
				line += words[k];
				if (k != j - 1) {
					line += string(spaceEach + (extra-- > 0 ? 1 : 0), ' ');
				}
			}
		}

		result.push_back(line);
		i = j;
	}

	return result;
}

#include "assert.hpp"

int main() {
    vector<string> words1 = {"This", "is", "an", "example", "of", "text", "justification."};
    vector<string> expected1 = {
        "This    is    an",
        "example  of text",
        "justification.  "
    };
    ASSERT_EQ(fullJustify(words1, 16), expected1);

    vector<string> words2 = {"What","must","be","acknowledgment","shall","be"};
    vector<string> expected2 = {
        "What   must   be",
        "acknowledgment  ",
        "shall be        "
    };
    ASSERT_EQ(fullJustify(words2, 16), expected2);

    vector<string> words3 = {"Science","is","what","we","understand","well","enough","to","explain",
                             "to","a","computer.","Art","is","everything","else","we","do"};
    vector<string> expected3 = {
        "Science  is  what we",
        "understand      well",
        "enough to explain to",
        "a  computer.  Art is",
        "everything  else  we",
        "do                  "
    };
    ASSERT_EQ(fullJustify(words3, 20), expected3);

    return 0;
}