#include <vector>

using namespace std;

int findPeakElement(vector<int>& nums) {
    int start = 0;
    int end = nums.size() - 1;

    while (start < end) {
        int mid = start + (end - start) / 2;

        // Check if mid is a peak
        if (nums[mid] > nums[mid + 1]) {
            // Peak is on the left side (including mid)
            end = mid;
        } else {
            // Peak is on the right side
            start = mid + 1;
        }
    }
    // When start == end, it points to a peak element
    return start;
}

#include "assert.hpp"

int main() {
    vector<int> nums = {1, 2, 3, 1};
    ASSERT_EQ(findPeakElement(nums), 2);

    nums = {1, 2, 1, 3, 5, 6, 4};
    ASSERT_EQ(findPeakElement(nums), 5);
}