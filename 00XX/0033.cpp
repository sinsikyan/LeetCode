#include <vector>

using namespace std;

int search(vector<int>& nums, int target, int start, int end) {
    int mid = (start + end) / 2;
    if (nums[mid] == target) return mid;
    if (start +1 == end) return -1;
    if (nums[start] < nums[mid]) {
        if (target >= nums[start] && target < nums[mid]) {
            return search(nums, target, start, mid);
        } else {
            return search(nums, target, mid, end);
        }
    } else {
        if (target > nums[mid] && target <= nums[end - 1]) {
            return search(nums, target, mid, end);
        } else {
            return search(nums, target, start, mid);
        }
    }
}

int search(vector<int>& nums, int target) {
    return search(nums, target, 0, nums.size());
}

#include "assert.hpp"

int main() {
    vector<int> nums = {4,5,6,7,0,1,2};
    ASSERT_EQ(search(nums, 0), 4);
    ASSERT_EQ(search(nums, 3), -1);
    ASSERT_EQ(search(nums, 6), 2);
}