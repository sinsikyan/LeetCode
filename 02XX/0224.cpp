#include <string>
#include <stack>
using namespace std;

int calculate(string s) {
	int ans = 0, num = 0, sign = 1;
	stack<int> stk;
	stk.push(sign);

	for (char c : s) {
		if (isdigit(c)) {
			num = num * 10 + (c - '0');
		} else if (c == '+' || c == '-') {
			ans += sign * num;
			sign = (c == '+' ? 1 : -1) * stk.top();
			num = 0;
		} else if (c == '(') {
			stk.push(sign);
		} else if (c == ')') {
			stk.pop();
		}
	}
	return ans + sign * num;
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
    return 0;
}