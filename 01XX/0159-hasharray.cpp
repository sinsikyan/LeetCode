#include <string>
#include <algorithm>
using namespace std;

int lengthOfLongestSubstringTwoDistinct(string s) {
    int n = s.size();
    int count[26] = {0};   // frequency table for lowercase letters
    int distinct = 0;      // number of distinct chars in current window
    int j = 0, i = 0;

    for (i = 0; i < n; i++) {
        int id = s[i] - 'a';
        if (count[id] == 0) distinct++;
        count[id]++;

        if (distinct > 2) {
            int left_id = s[j] - 'a';
            count[left_id]--;
            if (count[left_id] == 0) distinct--;
            j++;
        }
    }
    return i - j;
}

#include "0159.hpp"