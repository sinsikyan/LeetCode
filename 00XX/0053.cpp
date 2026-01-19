#include <vector>
using namespace std;

int maxSubArray(vector<int>& nums) {
    int currSum=nums[0], maxSum=nums[0];
    for (int i=1; i<nums.size(); i++) {
        currSum = max(nums[i], currSum+nums[i]);
        maxSum = max(maxSum, currSum);
    }
    return maxSum;
}

#include "assert.hpp"

int main() {
    {
        vector<int> nums = {-2,1,-3,4,-1,2,1,-5,4};
        ASSERT_EQ(maxSubArray(nums), 6);
    }
    {
        vector<int> nums = {1};
        ASSERT_EQ(maxSubArray(nums), 1);
    }
    {
        vector<int> nums = {5,4,-1,7,8};
        ASSERT_EQ(maxSubArray(nums), 23);
    }
    return 0;
}