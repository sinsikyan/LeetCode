#include <vector>
using namespace std;

int search(vector<int>& nums, int target) {
    int start = 0, end = nums.size();

    while (start < end) {
        int mid = (start + end) / 2;

        if (nums[mid] == target) return mid;

        // Left half is sorted
        if (nums[start] <= nums[mid]) {
            if (target >= nums[start] && target < nums[mid]) {
                end = mid;  // search left
            } else {
                start = mid + 1;  // search right
            }
        } 
        // Right half is sorted
        else {
            if (target > nums[mid] && target <= nums[end - 1]) {
                start = mid + 1;  // search right
            } else {
                end = mid;  // search left
            }
        }
    }

    return -1;
}

#include "assert.hpp"

int main() {
    vector<int> nums = {4,5,6,7,0,1,2};
    ASSERT_EQ(search(nums, 0), 4);
    ASSERT_EQ(search(nums, 3), -1);
    ASSERT_EQ(search(nums, 6), 2);
}