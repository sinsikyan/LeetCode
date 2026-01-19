#include <string>
#include <stack>
#include <algorithm>
using namespace std;

int longestValidParentheses(string s) {
   stack<int> st;
   st.push(-1) ;
   int max_length =0;
   for(int i =0;i<s.size();i++){
		if(s[i]=='('){
			st.push(i);
			
		}
		else{
			st.pop();
			if(st.empty()){
				st.push(i);
			}else{
				max_length = max(max_length,i-st.top());
			}
		}
   }return max_length;
}

#include "assert.hpp"

int main() {
    {
        string s = "(()";
        ASSERT_EQ(longestValidParentheses(s), 2);
    }
    {
        string s = ")()())";
        ASSERT_EQ(longestValidParentheses(s), 4);
    }
    {
        string s = "";
        ASSERT_EQ(longestValidParentheses(s), 0);
    }
    {
        string s = "()(())";
        ASSERT_EQ(longestValidParentheses(s), 6);
    }
    {
        string s = "())((())";
        ASSERT_EQ(longestValidParentheses(s), 4);
    }
    return 0;
}