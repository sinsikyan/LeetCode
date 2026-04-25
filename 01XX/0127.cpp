#include <vector>
#include <string>
#include <unordered_set>
#include <queue>
using namespace std;

int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
	unordered_set<string> wordSet(wordList.begin(), wordList.end());
	if (!wordSet.count(endWord)) return 0;

	queue<pair<string, int>> q;
	q.push({beginWord, 1});

	while (!q.empty()) {
		auto [word, length] = q.front();
		q.pop();

		if (word == endWord) return length;

		for (int i = 0; i < word.size(); ++i) {
			char original = word[i];
			for (char c = 'a'; c <= 'z'; ++c) {
				word[i] = c;
				if (wordSet.count(word)) {
					q.push({word, length + 1});
					wordSet.erase(word);
				}
			}
			word[i] = original;
		}
	}
	return 0;
}

#include "assert.hpp"

int main() {
	vector<string> wordList;

	wordList = {"hot","dot","dog","lot","log","cog"};
	ASSERT_EQ(ladderLength("hit", "cog", wordList), 5);

	wordList = {"hot","dot","dog","lot","log"};
	ASSERT_EQ(ladderLength("hit", "cog", wordList), 0);
    
}