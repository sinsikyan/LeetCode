#include <array>
#include <string>
using namespace std;

class Trie {
    array<Trie*, 26> next{};
    bool hasEnd =false;
public:
    Trie() {}
    
    void insert(const string& word, int i=0) {
        if (i==word.size()) {hasEnd =true; return;}
        auto& nextTrie =this->next[word[i]-'a'];
        if (nextTrie==nullptr) nextTrie =new Trie();
        nextTrie->insert(word, i+1);
    }
    
    bool search(const string& word, int i=0) {
        if (i==word.size()) return hasEnd;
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
    Trie trie;
    trie.insert("apple");
    ASSERT_TRUE(trie.search("apple"));   // returns true
    ASSERT_FALSE(trie.search("app"));     // returns false
    ASSERT_TRUE(trie.startsWith("app")); // returns true
    trie.insert("app");
    ASSERT_TRUE(trie.search("app"));     // returns true
    return 0;
}