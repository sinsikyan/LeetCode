#include <bits/stdc++.h>
using namespace std;

bool isValid(string s) {
    stack<char> mem;
    for(char c : s){
        if(c == '(' || c == '[' || c == '{') {
            mem.push(c);
        } else {
            if(mem.empty()) return false;
            char topChar = mem.top();
            if((c == ')' && topChar != '(') ||
               (c == ']' && topChar != '[') ||
               (c == '}' && topChar != '{')) {
                return false;
            }
            mem.pop();
        }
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
}