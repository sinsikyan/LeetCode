#include <string>
#include <unordered_map>
using namespace std;

int lengthOfLongestSubstringTwoDistinct(string s) {
    unordered_map<char, int> record;
    int start =0;
    int max_len =0;
    for (int i=0; i<s.length(); i++) {
        if (record.contains(s[i])) {
            record[s[i]]++;
        } else {
            record[s[i]] = 1;
            while (record.size()>2 and start<i) {
                record[s[start]]--;
                if (record[s[start]]==0) {
                    record.erase(s[start]);
                }
                start++;             
            }
        }
        max_len = max(max_len, i-start+1);
    }
    return max_len;
}

#include "assert.hpp"

int main() {
    string s;
    
    s = "eceba";
    ASSERT_EQ(lengthOfLongestSubstringTwoDistinct(s), 3);

    s = "ccaabbb";
    ASSERT_EQ(lengthOfLongestSubstringTwoDistinct(s), 5);

    s = "kejfcoieurivcjnrijwcnirtbivrbntoijnir";
    ASSERT_EQ(lengthOfLongestSubstringTwoDistinct(s), 2);
}