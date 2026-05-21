#include <queue>
using namespace std;

class MyStack {
    queue<int> tmp, stack;

public:
    MyStack() {}
    
    void push(int x) {
        tmp.push(x);
        while (!stack.empty()) {
            tmp.push(stack.front());
            stack.pop();
        }
        swap(tmp, stack);
    }
     
    int pop() {
        int front = stack.front();
        stack.pop();
        return front;
    }
    
    int top() {
        return stack.front();
    }
    
    bool empty() {
        return stack.empty();
    }
};

#include "0225.hpp"