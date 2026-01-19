#include <vector>
#include <unordered_map>
using namespace std;

vector<int> twoSum(vector<int>& nums, int target) {
	std::unordered_map<int, int> hashtb; //value, index

	for (int i = 0; i < nums.size(); i++) {
		int temp = target - nums[i];

		if (hashtb.find(temp)!=hashtb.end() ) {
			return {hashtb[temp],i};
		}
		hashtb[nums[i]] = i;
		
	}
	return { 0,0 };
}

#include "assert.hpp"

int main() {
    {
        vector<int> nums = {2, 7, 11, 15};
        int target = 9;
        vector<int> expected = {0, 1};
        vector<int> output = twoSum(nums, target);
        ASSERT_EQ(output, expected);
    }
    {
        vector<int> nums = {3, 2, 4};
        int target = 6;
        vector<int> expected = {1, 2};
        vector<int> output = twoSum(nums, target);
        ASSERT_EQ(output, expected);
    }
    {
        vector<int> nums = {3, 3};
        int target = 6;
        vector<int> expected = {0, 1};
        vector<int> output = twoSum(nums, target);
        ASSERT_EQ(output, expected);
    }
    return 0;
}