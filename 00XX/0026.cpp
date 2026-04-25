#include <vector>
using namespace std;

int removeDuplicates(vector<int>& nums) {
    int i = 0;

    for (const int num : nums)
	    if (i < 1 || num > nums[i - 1])
	        nums[i++] = num;

    return i;
}

#include "assert.hpp"

int main() {
    vector<int> nums, expected;
    
    nums = {1, 1, 2};
    expected = {1, 2};
    ASSERT_EQ(removeDuplicates(nums), 2);
    nums.resize(2);
    ASSERT_EQ(nums, expected);

    nums = {0,0,1,1,1,2,2,3,3,4};
    expected = {0, 1, 2, 3, 4};
    ASSERT_EQ(removeDuplicates(nums), 5);
    nums.resize(5);
    ASSERT_EQ(nums, expected);
}