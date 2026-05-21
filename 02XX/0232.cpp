#include <stack>
using namespace std;

class MyQueue {
    stack<int> in, out;

    void transfer() {
        while (!in.empty()) {
            out.push(in.top());
            in.pop();
        }
    }

public:
    void push(int x) {
        in.push(x); // O(1)
    }

    int pop() {
        if (out.empty()) transfer();
        int val = out.top();
        out.pop();
        return val; // amortized O(1)
    }

    int peek() {
        if (out.empty()) transfer();
        return out.top(); // amortized O(1)
    }

    bool empty() {
        return in.empty() && out.empty();
    }
};


#include "assert.hpp"

int main() {
    MyQueue myQueue = MyQueue();
    myQueue.push(1); // queue is: [1]
    myQueue.push(2); // queue is: [1, 2] (leftmost is front of the queue)
    
    ASSERT_EQ(myQueue.peek(), 1); // return 1
    ASSERT_EQ(myQueue.pop(), 1); // return 1, queue is [2]
    ASSERT_FALSE(myQueue.empty()); // return false
}