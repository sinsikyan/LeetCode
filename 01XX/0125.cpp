#include <cctype>
#include <string>
using namespace std;

bool isPalindrome(string s) {
	string word;
	for(char ch : s){
		if(isalnum(ch)){
			word += tolower(ch);
		}
	}

	int left = 0;
	int right = word.length() - 1;
	while(left < right){
		if(word[left] == word[right]){
			left++;
			right--;
			continue;
		}
		else{
			return false;
		}
	}
	return true;
}

#include "assert.hpp"

int main() {
    ASSERT_TRUE(isPalindrome("A man, a plan, a canal: Panama"));
    ASSERT_FALSE(isPalindrome("race a car"));
    ASSERT_TRUE(isPalindrome(" "));
    return 0;
}