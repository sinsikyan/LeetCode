#include <vector>
#include <unordered_map>
using namespace std;

vector<int> twoSum(vector<int>& nums, int target) {
	unordered_map<int, int> hashtb; //value, index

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
    vector<int> nums, expected;
    int target;

    nums = {2, 7, 11, 15};
    target = 9;
    expected = {0, 1};
    ASSERT_EQ(twoSum(nums, target), expected);
    
    nums = {3, 2, 4};
    target = 6;
    expected = {1, 2};
    ASSERT_EQ(twoSum(nums, target), expected);

    nums = {3, 3};
    target = 6;
    expected = {0, 1};
    ASSERT_EQ(twoSum(nums, target), expected);

}