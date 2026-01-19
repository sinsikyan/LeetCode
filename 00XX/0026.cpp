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
    vector<int> nums = {1, 1, 2};
    ASSERT_EQ(removeDuplicates(nums), 2);
    ASSERT_EQ(vector<int>(nums.begin(), nums.begin() + 2), vector<int>({1, 2}));

    nums = {0,0,1,1,1,2,2,3,3,4};
    ASSERT_EQ(removeDuplicates(nums), 5);
    ASSERT_EQ(vector<int>(nums.begin(), nums.begin() + 5), vector<int>({0, 1, 2, 3, 4}));
}