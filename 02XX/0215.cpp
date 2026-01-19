#include <vector>
#include <queue>
using namespace std;

int findKthLargest(vector<int>& nums, int k) {
    priority_queue<int, vector<int>, greater<int>> minHeap; // min-heap

    for (int num : nums) {
        minHeap.push(num);
        if (minHeap.size() > k) {
            minHeap.pop(); // keep only k largest
        }
    }
    return minHeap.top(); // root is kth largest
}

#include "assert.hpp"

int main() {
    vector<int> nums;

    nums = {3,2,1,5,6,4};
    ASSERT_EQ(findKthLargest(nums, 2), 5);

    nums = {3,2,3,1,2,4,5,5,6};
    ASSERT_EQ(findKthLargest(nums, 4), 4);
}