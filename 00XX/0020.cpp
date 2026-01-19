#include <bits/stdc++.h>
using namespace std;

bool isValid(string s) {
	stack<char> mem;
	char aim='0';
	
	auto close = [&](char c)->bool{
		switch(c){
			case '}':
			aim = '{';
			return true;
			case ']':
			aim = '[';
			return true;
			case ')':
			aim='(';
			return true;
			default:
			return false;
		}
	};

	for(char c:s){
		if(close(c)){
			if(mem.empty()) return false;
			if(mem.top()==aim){
				mem.pop();
			}else return false;
		}else mem.push(c);
	}

	return mem.empty();
}

#include "assert.hpp"

int main() {
    ASSERT_TRUE(isValid("()"));
    ASSERT_TRUE(isValid("()[]{}"));
    ASSERT_FALSE(isValid("(]"));
    ASSERT_FALSE(isValid("([)]"));
    ASSERT_TRUE(isValid("{[]}"));
    ASSERT_FALSE(isValid("]"));
    return 0;
}