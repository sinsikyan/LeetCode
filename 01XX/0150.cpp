#include <vector>
#include <string>
#include <stack>
using namespace std;

int evalRPN(vector<string>& tokens) {
	stack<int> vals;

	for(string s:tokens){
		if (isdigit(s.back())) {
			vals.push(stoi(s));
			continue;
		}

		int b = vals.top(); vals.pop();
		int a = vals.top(); vals.pop();

		if(s=="+"){
			vals.push(a+b);
			continue;
		}
		if(s=="-"){
			vals.push(a-b);
			continue;
		}
		if(s=="*"){
			vals.push(a*b);
			continue;
		}
		if(s=="/"){
			vals.push(a/b);
			continue;
		}

	}
	return vals.top();
	
}

#include "assert.hpp"

int main() {
	vector<string> tokens;

	// ((2 + 1) * 3) = 9
	tokens = {"2", "1", "+", "3", "*"};  
	ASSERT_EQ(evalRPN(tokens), 9);

	// (4 + (13 / 5)) = 6
	tokens = {"4", "13", "5", "/", "+"};  
	ASSERT_EQ(evalRPN(tokens), 6);
    
	// ((10 * (6 / ((9 + 3) * -11))) + 17) + 5 = 22
	tokens = {"10", "6", "9", "3", "+", "-11", "*", "/", "*", "17", "+", "5", "+"};  
	ASSERT_EQ(evalRPN(tokens), 22);
}