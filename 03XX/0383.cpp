#include <string>
using namespace std;

bool canConstruct(string ransomNote, string magazine) {
	int array[26]={0}; 
	for (auto letter:magazine){
		array[letter-'a']++; 
	}
	for (auto letter:ransomNote){
		array[letter-'a']--;
		if (array[letter-'a']<0){
			return false;
		}
	}
	return true;
}

#include "assert.hpp"

int main() {
    ASSERT_FALSE(canConstruct("a", "b"));
    ASSERT_FALSE(canConstruct("aa", "ab"));
    ASSERT_TRUE(canConstruct("aa", "aab"));
}