#include <string>
#include <vector>
#include <unordered_map>
using namespace std;

vector<int> findSubstring(string s, vector<string>& words) {
    if (s.empty() || words.empty()) return {};
    int wordCount = words.size();
    int wordLen = words[0].length();
    int wordTotalLen = wordCount * wordLen;
    vector<int> result;
    unordered_map<string, int> wordFreq;
    
    for (const string& word : words) wordFreq[word]++;
    for (int i=0; i<wordLen; i++) {
        unordered_map<string, int> seen;
        int l=i, r=i, count=0;
        for (;r<s.length()-wordLen+1; r+=wordLen) {
            string subStr = s.substr(r, wordLen);
            if (!wordFreq.contains(subStr)) {
                // invalid word, move the start of the sliding window to here
                seen.clear();
                l = r+wordLen;
                count=0;
                continue;
            }
            if (seen[subStr]==wordFreq[subStr]) {
                // word count excessed, remove the words from the front of the substring until the word remove == subStr 
                while (true) {
                    string str = s.substr(l, wordLen);
                    l+=wordLen;
                    if (str==subStr) break;
                    seen[str]--;
                    count--;
                }
            } else {
                // valid, add to seen
                seen[subStr]++;
                count++;
                if (count==wordCount) {
                    // check if all words are used
                    result.push_back(l);
                    string str = s.substr(l, wordLen);
                    seen[str]--;
                    l+=wordLen;
                    count--;
                }
            }
        }
    }
    return result;
}

#include "assert.hpp"

int main() {
    {
        string s = "barfoothefoobarman";
        vector<string> words = {"foo","bar"};
        vector<int> expected = {0,9};
        ASSERT_EQ(findSubstring(s, words), expected);
    }
    {
        string s = "wordgoodgoodgoodbestword";
        vector<string> words = {"word","good","best","word"};
        vector<int> expected = {};
        ASSERT_EQ(findSubstring(s, words), expected);
    }
    {
        string s = "barfoofoobarthefoobarman";
        vector<string> words = {"bar","foo","the"};
        vector<int> expected = {6,9,12};
        ASSERT_EQ(findSubstring(s, words), expected);
    }
    {
        string s = "lingmindraboofooowingdingbarrwingmonkeypoundcake";
        vector<string> words = {"fooo","barr","wing","ding","wing"};
        vector<int> expected = {13};
        ASSERT_EQ(findSubstring(s, words), expected);
    }
    {
        string s = "aaaaaaaaaaaaaa";
        vector<string> words = {"aa","aa","aa"};
        vector<int> expected = {0, 2, 4, 6, 8, 1, 3, 5, 7};
        ASSERT_EQ(findSubstring(s, words), expected);
    }

    return 0;
}