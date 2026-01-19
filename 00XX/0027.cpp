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
    {
        vector<int> nums = {3, 2, 2, 3};
        int val = 3;
        int expected_k = 2;
        vector<int> expected_nums = {2, 2};

        int k = removeElement(nums, val);
        ASSERT_EQ(k, expected_k);
        nums.resize(k);
        ASSERT_EQ(nums, expected_nums);
    }
    {
        vector<int> nums = {0,1,2,2,3,0,4,2};
        int val = 2;
        int expected_k = 5;
        vector<int> expected_nums = {0,1,3,0,4};

        int k = removeElement(nums, val);
        ASSERT_EQ(k, expected_k);
        nums.resize(k);
        ASSERT_EQ(nums, expected_nums);
    }
    {
        vector<int> nums = {};
        int val = 1;
        int expected_k = 0;
        vector<int> expected_nums = {};

        int k = removeElement(nums, val);
        ASSERT_EQ(k, expected_k);
        nums.resize(k);
        ASSERT_EQ(nums, expected_nums);
    }
    {
        vector<int> nums = {1,1,1,1};
        int val = 1;
        int expected_k = 0;
        vector<int> expected_nums = {};

        int k = removeElement(nums, val);
        ASSERT_EQ(k, expected_k);
        nums.resize(k);
        ASSERT_EQ(nums, expected_nums);
    }
    return 0;
}