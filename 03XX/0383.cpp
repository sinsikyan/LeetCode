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
    {
        string ransomNote = "a";
        string magazine = "b";
        bool expected = false;
        ASSERT_EQ(canConstruct(ransomNote, magazine), expected);
    }
    {
        string ransomNote = "aa";
        string magazine = "ab";
        bool expected = false;
        ASSERT_EQ(canConstruct(ransomNote, magazine), expected);
    }
    {
        string ransomNote = "aa";
        string magazine = "aab";
        bool expected = true;
        ASSERT_EQ(canConstruct(ransomNote, magazine), expected);
    }
    return 0;
}