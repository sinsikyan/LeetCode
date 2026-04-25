#include <vector>
using namespace std;

int rob(vector<int>& nums) {
    if (nums.empty()) return 0;
    int prev1 = 0; // max till previous house
    int prev2 = 0; // max till house before previous
    for (int num : nums) {
        int temp = max(prev1, prev2 + num);
        prev2 = prev1;
        prev1 = temp;
    }
    return prev1;
}

#include "assert.hpp"

int main() {
    vector<int> nums;
    
    nums = {1,2,3,1};
    ASSERT_EQ(rob(nums), 4);
    nums = {2,7,9,3,1};
    ASSERT_EQ(rob(nums), 12);
}