#include <array>
#include <string>
#include <vector>
using namespace std;

struct Trie {
    array<Trie*, 26> next{};
    bool hasEnd =false;
    string word;

    Trie() {}
    
    void insert(const string& word, int i=0) {
        if (i==word.size()) {
            hasEnd =true;
            this->word =word;
            return;
        }
        auto& nextTrie =next[word[i]-'a'];
        if (nextTrie==nullptr) nextTrie =new Trie();
        nextTrie->insert(word, i+1);
    }
};

void dfs(
    vector<vector<char>>& board, 
    int i, int j, 
    vector<vector<bool>>& visited, 
    Trie& trie, 
    string& str, 
    vector<string>& foundWords
) {
    if (i<0 or i>=board.size()) return;
    if (j<0 or j>=board[0].size()) return;
    if (!trie.next[board[i][j]-'a']) return;
    if (visited[i][j]) return; visited[i][j] =true;
    

    visited[i][j] =true;
    Trie* nextNode = trie.next[board[i][j]-'a'];
    if (nextNode->hasEnd) {
        foundWords.push_back(nextNode->word);
        nextNode->hasEnd =false;
    }
    dfs(board, i-1, j, visited, *nextNode, str, foundWords);
    dfs(board, i+1, j, visited, *nextNode, str, foundWords);
    dfs(board, i, j-1, visited, *nextNode, str, foundWords);
    dfs(board, i, j+1, visited, *nextNode, str, foundWords);
    visited[i][j] =false;
}

vector<string> findWords(vector<vector<char>>& board, vector<string>& words) {    
    Trie trie;
    for (string& str: words) trie.insert(str);

    vector<string> foundWords;
    for (int i=0; i<board.size(); i++) 
    for (int j=0; j<board[0].size(); j++) {
        vector<vector<bool>> visited(board.size(), vector<bool>(board[0].size(), false));
        string str;
        dfs(board, i, j, visited, trie, str, foundWords);
    }
    return foundWords;
}

#include "assert.hpp"
#include <algorithm>

int main() {
    {
        vector<vector<char>> board = {
            {'o','a','a','n'},
            {'e','t','a','e'},
            {'i','h','k','r'},
            {'i','f','l','v'}
        };
        vector<string> words = {"oath","pea","eat","rain"};
        vector<string> expected = {"oath","eat"};
        vector<string> result = findWords(board, words);
        sort(result.begin(), result.end());
        sort(expected.begin(), expected.end());
        ASSERT_EQ(result, expected);
    }
    {
        vector<vector<char>> board = {
            {'a','b'},
            {'c','d'}
        };
        vector<string> words = {"abcb"};
        vector<string> expected = {};
        vector<string> result = findWords(board, words);
        sort(result.begin(), result.end());
        sort(expected.begin(), expected.end());
        ASSERT_EQ(result, expected);
    }
    return 0;
}