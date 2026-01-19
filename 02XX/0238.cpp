#include <vector>
using namespace std;

vector<int> productExceptSelf(vector<int>& nums) {
	int n = nums.size();
	vector<int> ans(n);
	for (int i = 0, left = 1; i < n; ++i) {
		ans[i] = left;
		left *= nums[i];
	}
	for (int i = n - 1, right = 1; ~i; --i) {
		ans[i] *= right;
		right *= nums[i];
	}
	return ans;
}

#include "assert.hpp"

int main() {
    {
        vector<int> nums = {1, 2, 3, 4};
        vector<int> expected = {24, 12, 8, 6};
        ASSERT_EQ(productExceptSelf(nums), expected);
    }
    {
        vector<int> nums = {-1, 1, 0, -3, 3};
        vector<int> expected = {0, 0, 9, 0, 0};
        ASSERT_EQ(productExceptSelf(nums), expected);
    }
    return 0;
}