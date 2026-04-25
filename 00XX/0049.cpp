#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>
using namespace std;

vector<vector<string>> groupAnagrams(vector<string>& strs) {
	unordered_map<string, vector<string>> hash;
	for (const string& str : strs) {
		string key = str;
		sort(key.begin(), key.end());  // Sort characters to form the key
		hash[key].push_back(str);      // Group anagrams under the same key
	}

	vector<vector<string>> result;
	for (auto& pair : hash) {
		result.push_back(pair.second); // Collect all grouped anagrams
	}

	return result;
}

#include "assert.hpp"

int main() {
    vector<string> input;
    vector<vector<string>> expected;

    input = {"eat", "tea", "tan", "ate", "nat", "bat"};
    expected = {{"bat"}, {"tan", "nat"}, {"eat", "tea", "ate"}};
    ASSERT_EQ(groupAnagrams(input), expected);

    input = {""};
    expected = {{""}};
    ASSERT_EQ(groupAnagrams(input), expected);

    input = {"a"};
    expected = {{"a"}};
    ASSERT_EQ(groupAnagrams(input), expected);
}