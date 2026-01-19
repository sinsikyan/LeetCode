#include <vector>

using namespace std;

int searchInsert(vector<int>& nums, int target, int start, int end) {
    int mid = (start + end) /2;
    if (start +1== end) return (target <= nums[start] ? start : end);
    if (nums[mid] == target) return mid;
    if (target < nums[mid]) {
        return searchInsert(nums, target, start, mid);
    } else {
        return searchInsert(nums, target, mid, end);
    }
}

int searchInsert(vector<int>& nums, int target) {
    return searchInsert(nums, target, 0, nums.size());
}

#include "assert.hpp"
#include <iostream>

int main() {
    vector<int> nums = {1,3,5,6};
    ASSERT_EQ(searchInsert(nums, 5), 2);
    ASSERT_EQ(searchInsert(nums, 2), 1);
    ASSERT_EQ(searchInsert(nums, 0), 0);
}