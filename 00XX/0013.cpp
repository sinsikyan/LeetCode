#include <string>
#include <unordered_map>
using namespace std;

int romanToInt(string s) {
	unordered_map<char, int> values = {
		{'I', 1}, {'V', 5}, {'X', 10},
		{'L', 50}, {'C', 100}, {'D', 500}, {'M', 1000}
	};
	
	int result = 0;
	for (int i = 0; i < s.size(); i++) {
		int curr = values[s[i]];
		int next = (i + 1 < s.size()) ? values[s[i+1]] : 0;
		
		if (curr < next) result -= curr;
		else result += curr;
	}
	return result;
}

#include "assert.hpp"

int main() {
    {
        string s = "III";
        ASSERT_EQ(romanToInt(s), 3);
    }
    {
        string s = "IV";
        ASSERT_EQ(romanToInt(s), 4);
    }
    {
        string s = "IX";
        ASSERT_EQ(romanToInt(s), 9);
    }
    {
        string s = "LVIII";
        ASSERT_EQ(romanToInt(s), 58);
    }
    {
        string s = "MCMXCIV";
        ASSERT_EQ(romanToInt(s), 1994);
    }
    return 0;
}