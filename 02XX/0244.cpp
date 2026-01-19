#include <string>
#include <stack>
#include <cctype>
using namespace std;

int calculate(string s) {
	int ans = 0, val = 0, sign = 1;

	stack<int> mystack;
	for (char c : s) {
		if (isdigit(c)) {
			val = val * 10 - '0' +c;
		}
		else if (c == '+'||c=='-') {
			ans = ans + sign * val;
			val = 0;
			sign = (c == '+') ? 1 : -1;
		}
		else if (c == '(') {
			mystack.push(ans);
			mystack.push(sign);
			ans = 0; sign = 1;
		}
		else if(c == ')') {
			ans = ans + sign * val;
			ans *= mystack.top(); mystack.pop();
			ans += mystack.top(); mystack.pop();
			val = 0;
		}
	}
	ans += sign * val;

	return ans;
}

#include "assert.hpp"

int main() {
    {
        string s = "1 + 1";
        ASSERT_EQ(calculate(s), 2);
    }
    {
        string s = " 2-1 + 2 ";
        ASSERT_EQ(calculate(s), 3);
    }
    {
        string s = "(1+(4+5+2)-3)+(6+8)";
        ASSERT_EQ(calculate(s), 23);
    }
    {
        string s = "2147483647";
        ASSERT_EQ(calculate(s), 2147483647);
    }
    return 0;
}