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
    ASSERT_EQ(romanToInt("III"), 3);
    ASSERT_EQ(romanToInt("IV"), 4);
    ASSERT_EQ(romanToInt("IX"), 9);
    ASSERT_EQ(romanToInt("LVIII"), 58);
    ASSERT_EQ(romanToInt("MCMXCIV"), 1994);
}