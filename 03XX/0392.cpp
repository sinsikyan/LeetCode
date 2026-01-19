#include <string>
using namespace std;

bool isSubsequence(string s, string t) {
	if(t.length()<s.length()) return false;
	if(t.length()==0)return true;
	int S=0,T=0;
	while(T<t.length()){
		if(t[T]==s[S]){
			S++;
		}
		T++;
		if(S==s.length()) return true; 
	}
	return false;
}

#include "assert.hpp"

int main() {
    ASSERT_TRUE(isSubsequence("abc", "ahbgdc"));
    ASSERT_FALSE(isSubsequence("axc", "ahbgdc"));
    return 0;
}