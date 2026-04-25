#include <vector>
using namespace std;

int findMin(vector<int>& nums) {
    int left = 0, right = nums.size() - 1;
    while (left < right) {
        int mid = left + (right - left) / 2;
        if (nums[mid] > nums[right]) {
            // Minimum is in the right part
            left = mid + 1;
        } else {
            // Minimum is in the left part including mid
            right = mid;
        }
    }
    return nums[left];
}

#include "assert.hpp"

int main() {
    vector<int> nums;
    
    nums= {3,4,5,1,2};
    ASSERT_EQ(findMin(nums), 1);

    nums = {4,5,6,7,0,1,2};
    ASSERT_EQ(findMin(nums), 0);

    nums = {11,13,15,17};
    ASSERT_EQ(findMin(nums), 11);

    nums = {5,1,2,3,4};
    ASSERT_EQ(findMin(nums), 1);
}