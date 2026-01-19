#include <vector>
using namespace std;

bool canJump(vector<int>& nums) {
	int reach = 0;
	for (int i = 0; i < nums.size(); ++i) {
		if (i > reach) return false; // Can't reach this index
		reach = max(reach, i + nums[i]); // Update max reachable index
	}
	return true;
}

#include "assert.hpp"

int main() {
    {
        vector<int> nums = {2,3,1,1,4};
        ASSERT_TRUE(canJump(nums));
    }
    {
        vector<int> nums = {3,2,1,0,4};
        ASSERT_FALSE(canJump(nums));
    }
    {
        vector<int> nums = {0};
        ASSERT_TRUE(canJump(nums));
    }
    {
        vector<int> nums = {2,0,0};
        ASSERT_TRUE(canJump(nums));
    }
    {
        vector<int> nums = {1,1,1,0};
        ASSERT_TRUE(canJump(nums));
    }
    {
        vector<int> nums = {1,2,3};
        ASSERT_TRUE(canJump(nums));
    }
    return 0;
}