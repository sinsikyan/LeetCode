#include <array>
#include <string>
using namespace std;

class WordDictionary {
    array<WordDictionary*, 26> next{};
    bool hasEnd =false;

    bool searchWild(const string& word, int i) {
        for (auto& nextTrie: next) {
            if (nextTrie and nextTrie->search(word, i+1))
	            return true;
        }
        return false;
    }

public:
    WordDictionary() {}
    
    void addWord(const string& word, int i=0) {
        if (i==word.size()) {hasEnd =true; return;}
        auto& nextTrie =this->next[word[i]-'a'];
        if (nextTrie==nullptr) nextTrie =new WordDictionary();
        nextTrie->addWord(word, i+1);
    }
    
    bool search(const string& word, int i=0) {
        if (i==word.size()) return hasEnd;
        if (word[i]=='.') return searchWild(word, i);
        auto& nextTrie =this->next[word[i]-'a'];
        if (nextTrie==nullptr) return false;
        return nextTrie->search(word, i+1);
    }
    
    bool startsWith(const string& prefix, int i=0) {
        if (i==prefix.size()) return true;
        auto& nextTrie =this->next[prefix[i]-'a'];
        if (nextTrie==nullptr) return false;
        return nextTrie->startsWith(prefix, i+1);
    }
};

#include "assert.hpp"

int main() {
    WordDictionary wordDictionary;
    wordDictionary.addWord("bad");
    wordDictionary.addWord("dad");
    wordDictionary.addWord("mad");
    ASSERT_FALSE(wordDictionary.search("pad")); // return False
    ASSERT_TRUE(wordDictionary.search("bad")); // return True
    ASSERT_TRUE(wordDictionary.search(".ad")); // return True
    ASSERT_TRUE(wordDictionary.search("b..")); // return True
    return 0;
}