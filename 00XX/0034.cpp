#include <vector>
#include <algorithm>
using namespace std;

vector<int> searchRange(vector<int>& nums, int target) {
    int n = nums.size();
    int left = lower_bound(nums.begin(), nums.end(), target) - nums.begin();
    int right = upper_bound(nums.begin(), nums.end(), target) - nums.begin() - 1;
    if (left == n || nums[left] != target) {
        return {-1, -1};
    }
    return {left, right};
}

#include "assert.hpp"

int main() {
    vector<int> nums = {5,7,7,8,8,10};
    ASSERT_EQ(searchRange(nums, 8), vector<int>({3,4}));
    ASSERT_EQ(searchRange(nums, 6), vector<int>({-1,-1}));
    ASSERT_EQ(searchRange(nums, 4), vector<int>({-1,-1}));
    ASSERT_EQ(searchRange(nums, 5), vector<int>({0,0}));
    ASSERT_EQ(searchRange(nums, 10), vector<int>({5,5}));
    ASSERT_EQ(searchRange(nums, 11), vector<int>({-1,-1}));

    nums = {};
    ASSERT_EQ(searchRange(nums, 0), vector<int>({-1,-1}));

}