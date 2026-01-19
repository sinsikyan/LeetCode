#include <stack>
using namespace std;

class MinStack {
public:
    stack<int> value_stack;
    stack<int> min_stack;

    MinStack() {
        value_stack = {};
        min_stack = {};
    }
    
    void push(int val) {
        value_stack.push(val);
        auto min = (min_stack.empty() || val < min_stack.top()) ? val : min_stack.top();
        min_stack.push(min);
    }
    
    void pop() {
        value_stack.pop();
        min_stack.pop();
    }
    
    int top() {
        return value_stack.top();
    }
    
    int getMin() {
        return min_stack.top();
    }
};

#include "assert.hpp"

int main() {
    MinStack minStack;
    minStack.push(-2);
    minStack.push(0);
    minStack.push(-3);
    ASSERT_EQ(minStack.getMin(), -3); // return -3
    minStack.pop();
    ASSERT_EQ(minStack.top(), 0);      // return 0
    ASSERT_EQ(minStack.getMin(), -2); // return -2
    return 0;
}