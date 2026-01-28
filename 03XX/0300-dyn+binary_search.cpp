#include <vector>
using namespace std;

int lengthOfLIS(vector<int>& nums) {
    vector<int> lis;
    for (int x : nums) {
        auto it = lower_bound(lis.begin(), lis.end(), x);
        if (it == lis.end()) lis.push_back(x);
        else *it = x;
    }
    return lis.size();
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
