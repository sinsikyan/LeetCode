#include <vector>
#include "assert.hpp"
using namespace std;

int lengthOfLIS(vector<int>& nums);

int main() {
    vector<int> nums;

    nums = {10,9,2,5,3,7,101,18};
    ASSERT_EQ(lengthOfLIS(nums), 4);

    nums = {0,1,0,3,2,3};
    ASSERT_EQ(lengthOfLIS(nums), 4);

    nums = {7,7,7,7,7,7,7};
    ASSERT_EQ(lengthOfLIS(nums), 1);
}