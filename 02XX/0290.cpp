#include <bits/stdc++.h>
using namespace std;

bool wordPattern(string pattern, string s) {
	vector <string> v;
	string a;
	stringstream ss(s);
	while(ss>>a) v.push_back(a);

	if(pattern.size()!=v.size()) return false;

	map<char, string> mp;
	map<string, char> mp2;

	int i=0;

	while(i<pattern.size()){
		if(mp[pattern[i]].empty()){
			if(mp2.count(v[i])) return false;

			mp[pattern[i]]=v[i];
			mp2[v[i]]=pattern[i];
		}
		else if(mp[pattern[i]]!=v[i]) return false;
		i++;
	
	}

	return true;
}

#include "assert.hpp"

int main() {
	ASSERT_TRUE(wordPattern("abba", "dog cat cat dog"));
	ASSERT_FALSE(wordPattern("abba", "dog cat cat fish"));
	ASSERT_FALSE(wordPattern("aaaa", "dog cat cat dog"));
	ASSERT_FALSE(wordPattern("abba", "dog dog dog dog"));
}