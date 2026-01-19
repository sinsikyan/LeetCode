#include <string>
#include <map>
using namespace std;

int romanToInt(string s) {
	map<char, int> m {
		{'I', 1},
		{'V', 5},
		{'X', 10},
		{'L', 50},
		{'C', 100},
		{'D', 500},
		{'M', 1000}
	};

	int ans =0;
	for(int i=0;i<s.length();i++) {
		if(m[s[i]] < m[s[i+1]]) {
			ans-= m[s[i]];
		}
		else {
			ans+=m[s[i]];
		}
	}

	return ans;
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