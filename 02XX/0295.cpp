#include <queue>
#include <algorithm>
using namespace std;

class MedianFinder {
    priority_queue<int> maxheap;
    priority_queue<int, vector<int>, greater<int>> minheap;
    int size =0;

public:
    MedianFinder() {}
    
    void addNum(int num) {
        size++;
        if (size%2 == 0) {
            minheap.push(num);
        } else {
            maxheap.push(num);
        }
        if (size == 1) return;
        while(maxheap.top() > minheap.top()) {
            int min = minheap.top(); minheap.pop();
            int max = maxheap.top(); maxheap.pop();
            minheap.push(max);
            maxheap.push(min);
        }
    }
    
    double findMedian() {
        if (size%2 == 0) {
            return (double)(maxheap.top() + minheap.top()) /2;
        } else {
            return maxheap.top();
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