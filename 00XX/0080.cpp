#include <vector>
using namespace std;

int removeDuplicates(vector<int>& nums) {
	int res = 0;
	for (int num : nums) {
		if (res < 2 || nums[res - 2] < num) {
			nums[res++] = num;
		}
	}
	return res; 
}

#include "assert.hpp"

int main() {
    vector<int> nums = {1,1,1,2,2,3};
    ASSERT_EQ(removeDuplicates(nums), 5);
    ASSERT_EQ(vector<int>(nums.begin(), nums.begin() + 5), vector<int>({1, 1, 2, 2, 3}));

    nums = {0,0,1,1,1,1,2,3,3};
    ASSERT_EQ(removeDuplicates(nums), 7);
    ASSERT_EQ(vector<int>(nums.begin(), nums.begin() + 7), vector<int>({0, 0, 1, 1, 2, 3, 3}));
}