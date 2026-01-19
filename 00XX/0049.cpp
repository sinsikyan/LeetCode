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
    {
        vector<string> input = {"eat", "tea", "tan", "ate", "nat", "bat"};
        vector<vector<string>> expected = {{"eat", "tea", "ate"}, {"tan", "nat"}, {"bat"}};
        vector<vector<string>> output = groupAnagrams(input);
        ASSERT_EQ(output.size(), expected.size());
        for (auto& group : expected) {
            sort(group.begin(), group.end());
        }
        for (auto& group : output) {
            sort(group.begin(), group.end());
        }
        sort(expected.begin(), expected.end());
        sort(output.begin(), output.end());
        ASSERT_EQ(output, expected);
    }
    {
        vector<string> input = {""};
        vector<vector<string>> expected = {{""}};
        vector<vector<string>> output = groupAnagrams(input);
        ASSERT_EQ(output, expected);
    }
    {
        vector<string> input = {"a"};
        vector<vector<string>> expected = {{"a"}};
        vector<vector<string>> output = groupAnagrams(input);
        ASSERT_EQ(output, expected);
    }
    return 0;
}