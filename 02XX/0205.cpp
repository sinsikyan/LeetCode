#include <string>
#include <unordered_map>
#include <unordered_set>
using namespace std;

bool isIsomorphic(string s, string t) {
	unordered_map<char,char> dict;
	unordered_set<int> t_set;

	for(int i=0;i<s.length();i++){
		if(dict.contains(s[i])){
			if(dict[s[i]]!=t[i]) return false;
		}else{
			dict[s[i]]=t[i];
		}
		t_set.insert(t[i]);
	}

	return dict.size()==t_set.size();
}

#include "assert.hpp"

int main() {
    {
        string s = "egg";
        string t = "add";
        ASSERT_TRUE(isIsomorphic(s, t));
    }
    {
        string s = "foo";
        string t = "bar";
        ASSERT_FALSE(isIsomorphic(s, t));
    }
    {
        string s = "paper";
        string t = "title";
        ASSERT_TRUE(isIsomorphic(s, t));
    }
    return 0;
}