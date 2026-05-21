#include "assert.hpp"

int main() {
    MyStack myStack = MyStack();
    myStack.push(1);
    myStack.push(2);
    
    ASSERT_EQ(myStack.top(), 2); // return 2
    ASSERT_EQ(myStack.pop(), 2); // return 2
    ASSERT_FALSE(myStack.empty()); // return False
}