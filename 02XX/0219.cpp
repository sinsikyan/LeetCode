#include <vector>
#include <unordered_map>
#include <cmath>
using namespace std;

bool containsNearbyDuplicate(vector<int>& nums, int k) {
	unordered_map<int, int> found;
	for (int i = 0; i < nums.size(); i++) {
		if (found.count(nums[i])) {
			if (abs(i - found[nums[i]]) <= k) {
				return true;
			}
		}
		found[nums[i]] = i;
	}
	return false;
}

#include "assert.hpp"

int main() {
    vector<int> nums = {1, 2, 3, 1};
    ASSERT_TRUE(containsNearbyDuplicate(nums, 3));
    
    nums = {1, 0, 1, 1};
    ASSERT_TRUE(containsNearbyDuplicate(nums, 1));

    nums = {1, 2, 3, 1, 2, 3};
    ASSERT_FALSE(containsNearbyDuplicate(nums, 2));
}