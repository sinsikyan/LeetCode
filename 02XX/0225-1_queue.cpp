#include <queue>
using namespace std;

class MyStack {
    queue<int> stack;

public:
    MyStack() {}

    void push(int x) {
        stack.push(x);
        for (int i=0; i<stack.size()-1; i++) {
            int front = stack.front();
            stack.pop();
            stack.push(front);
        }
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