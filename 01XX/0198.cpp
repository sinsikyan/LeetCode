#include <vector>
using namespace std;

int rob(vector<int>& nums) {
    vector<int> dp;
    for (int i=0; i<nums.size(); i++) {
        int op1 = (i-1>=0) ? dp[i-1] : 0;
        int op2 = (i-2>=0) ? dp[i-2] : 0;
        op2 += nums[i];
        dp.push_back(max(op1, op2));
    }
    return dp.back();
}

#include "assert.hpp"

int main() {
    vector<int> nums;
    
    nums = {1,2,3,1};
    ASSERT_EQ(rob(nums), 4);
    nums = {2,7,9,3,1};
    ASSERT_EQ(rob(nums), 12);
}