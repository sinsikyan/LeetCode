#include <vector>
using namespace std;

int removeElement(vector<int>& nums, int val) {
	int k=0;
	for(int i=0; i<nums.size();i++){
		if (val!=nums[i]){
			nums[k++] = nums[i];
		}
	}
	return k;
}

#include "assert.hpp"

int main() {
    vector<int> nums, expected;

    nums = {3, 2, 2, 3};
    expected = {2, 2};
    ASSERT_EQ(removeElement(nums, 3), 2);
    nums.resize(2);
    ASSERT_EQ(nums, expected);

    nums = {0,1,2,2,3,0,4,2};
    expected = {0,1,3,0,4};
    ASSERT_EQ(removeElement(nums, 2), 5);
    nums.resize(5);
    ASSERT_EQ(nums, expected);

    nums = {};
    expected = {};
    ASSERT_EQ(removeElement(nums, 1), 0);
    nums.resize(0);
    ASSERT_EQ(nums, expected);

    nums = {1, 1, 1, 1};
    expected = {};
    ASSERT_EQ(removeElement(nums, 1), 0);
    nums.resize(0);
    ASSERT_EQ(nums, expected);
}