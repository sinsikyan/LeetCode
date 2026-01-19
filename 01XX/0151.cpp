#include <sstream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

string reverseWords(string s) {
    istringstream iss(s);  
    vector<string> words;  
    string word;
    
    // Read words from the iss stream using whitespace as delimiter and store them in the words vector.
    while (iss >> word) {
        words.push_back(word);
    }
    
    // Reverse the elements in the vector.
    reverse(words.begin(), words.end());
    
    ostringstream oss;
    
    // Add all words from the words vector to oss, separated by a single space.
    if (!words.empty()) {
        oss << words[0];
        for (size_t i = 1; i < words.size(); i++) {
            oss << ' ' << words[i];
        }
    }
    
    return oss.str();
}

#include "assert.hpp"

int main() {
    ASSERT_EQ(reverseWords("the sky is blue"), "blue is sky the");
    ASSERT_EQ(reverseWords("  hello world  "), "world hello");
    ASSERT_EQ(reverseWords("a good   example"), "example good a");
    ASSERT_EQ(reverseWords("  Bob    Loves  Alice   "), "Alice Loves Bob");
    ASSERT_EQ(reverseWords("Alice does not even like bob"), "bob like even not does Alice");
    return 0;
}