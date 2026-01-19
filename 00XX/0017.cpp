#include <string>
#include <vector>
using namespace std;

vector<string> digtolets = {
    "abc",    
    "def",
    "ghi",
    "jkl",
    "mno",
    "pqrs",
    "tuv",
    "wxyz"
};

void algo(const string& digits, int i, string& str, vector<string>& ans) {
    if (i==digits.size()) {ans.push_back(str); return;}
    string& chars =digtolets[digits[i]-'2'];
    for(char c:chars) {
        str[i] =c;
        algo(digits, i+1, str, ans);
    }
    return;
}

vector<string> letterCombinations(string digits) {
    if (digits=="") return {};
    
    string str =digits;
    vector<string> ans;

    algo(digits, 0, str, ans);
    return ans;
}

#include "assert.hpp"

int main() {
    {
        string digits = "23";
        vector<string> expected = {
            "ad","ae","af",
            "bd","be","bf",
            "cd","ce","cf"
        };
        ASSERT_EQ(letterCombinations(digits), expected);
    }
    {
        string digits = "";
        vector<string> expected = {};
        ASSERT_EQ(letterCombinations(digits), expected);
    }
    {
        string digits = "2";
        vector<string> expected = {
            "a","b","c"
        };
        ASSERT_EQ(letterCombinations(digits), expected);
    }
    return 0;
}