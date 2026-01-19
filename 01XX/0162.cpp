#include <vector>

using namespace std;

int findPeakElement(vector<int>& nums, int start, int end) {
    int mid = (start + end) /2;
    bool l = (mid == 0) or (nums[mid-1] < nums[mid]);
    bool r = (mid == nums.size()-1) or (nums[mid] > nums[mid+1]);

    if (l and r) return mid;
    if (l) {
        return findPeakElement(nums, mid, end);
    } else {
        return findPeakElement(nums, start, mid);
    }
}

int findPeakElement(vector<int>& nums) {
    return findPeakElement(nums, 0, nums.size());
}

#include "assert.hpp"

int main() {
    vector<int> nums = {1, 2, 3, 1};
    ASSERT_EQ(findPeakElement(nums, 0, nums.size()), 2);

    nums = {1, 2, 1, 3, 5, 6, 4};
    ASSERT_EQ(findPeakElement(nums, 0, nums.size()), 5);
}