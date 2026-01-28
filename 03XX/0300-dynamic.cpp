#include <vector>
using namespace std;

int lengthOfLIS(vector<int>& nums) {
    vector<int> dp(nums.size(), 1);
    int ans =1;
    for (int i=0; i<nums.size(); i++) {
        for (int j=0; j<i; j++) {
            if (nums[j]<nums[i]) {
                dp[i] = max(dp[i], dp[j]+1);
            }
        }
        ans = max(ans, dp[i]);
    }
    return ans;
}

#include "assert.hpp"

int main() {
    vector<int> nums;

    nums = {10,9,2,5,3,7,101,18};
    ASSERT_EQ(lengthOfLIS(nums), 4);

    nums = {0,1,0,3,2,3};
    ASSERT_EQ(lengthOfLIS(nums), 4);

    nums = {7,7,7,7,7,7,7};
    ASSERT_EQ(lengthOfLIS(nums), 1);
}

