#include <queue>
#include <algorithm>
using namespace std;

class MedianFinder {
    priority_queue<int> maxheap; // smaller half
    priority_queue<int, vector<int>, greater<int>> minheap; // larger half

public:
    MedianFinder() {}

    void addNum(int num) {
        // Insert into maxheap (smaller half)
        maxheap.push(num);
        // Balance the heaps
        if (!minheap.empty() && maxheap.top() > minheap.top()) {
            int maxTop = maxheap.top(); maxheap.pop();
            int minTop = minheap.top(); minheap.pop();
            maxheap.push(minTop);
            minheap.push(maxTop);
        }

        // Maintain size property
        if (maxheap.size() < minheap.size()) {
            maxheap.push(minheap.top()); minheap.pop();
        } else if (maxheap.size() - minheap.size() > 1) {
            minheap.push(maxheap.top()); maxheap.pop();
        }
    }

    double findMedian() {
        if (maxheap.size() > minheap.size()) {
            return maxheap.top();
        } else {
            return (maxheap.top() + minheap.top()) / 2.0;
        }
    }
};

#include "assert.hpp"

int main() {
    MedianFinder medianFinder;

    medianFinder = MedianFinder();
    medianFinder.addNum(1);    // arr = [1]
    medianFinder.addNum(2);    // arr = [1, 2]
    ASSERT_EQ(medianFinder.findMedian(), 1.5);  // return 1.5 (i.e., (1 + 2) / 2)
    medianFinder.addNum(3);    // arr[1, 2, 3]
    ASSERT_EQ(medianFinder.findMedian(), 2); // return 2.0

    medianFinder = MedianFinder();
    medianFinder.addNum(-1);    // arr = [-1]
    ASSERT_EQ(medianFinder.findMedian(), -1.0);  // return -1.0
    medianFinder.addNum(-2);    // arr = [-2, -1]
    ASSERT_EQ(medianFinder.findMedian(), -1.5);  // return -1.5 (i.e., (-2 + -1) / 2)
    medianFinder.addNum(-3);    // arr = [-3, -2, -1]
    ASSERT_EQ(medianFinder.findMedian(), -2.0);  // return -2.0
    medianFinder.addNum(-4);    // arr = [-4, -3, -2, -1]
    ASSERT_EQ(medianFinder.findMedian(), -2.5);  // return -2.5 (i.e., (-3 + -2) / 2)
    medianFinder.addNum(-5);    // arr = [-5, -4, -3, -2, -1]
    ASSERT_EQ(medianFinder.findMedian(), -3.0);  // return -3.0
}