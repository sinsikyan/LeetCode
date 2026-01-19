#include <vector>
using namespace std;

int findMin(vector<int>& nums, int first, int last) {
    int mid = (first + last) /2;
    if (mid==0 or nums[mid-1]> nums[mid]) return nums[mid];
    if (nums[first]>nums[mid]) return findMin(nums, 0, mid);
    if (nums[mid]>nums[last-1]) return findMin(nums, mid, last);
    if (nums[first]>nums[last-1]) return findMin(nums, mid, last);
    return findMin(nums, first, mid);
}

int findMin(vector<int>& nums) {
    return findMin(nums, 0, nums.size());
}

#include "assert.hpp"

int main() {
    vector<int> nums = {3,4,5,1,2};
    ASSERT_EQ(findMin(nums), 1);

    nums = {4,5,6,7,0,1,2};
    ASSERT_EQ(findMin(nums), 0);

    nums = {11,13,15,17};
    ASSERT_EQ(findMin(nums), 11);

    nums = {5,1,2,3,4};
    ASSERT_EQ(findMin(nums), 1);
}