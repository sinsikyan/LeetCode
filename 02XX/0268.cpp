#include <vector>
using namespace std;

int missingNumber(vector<int>& nums) {
    int bitmask =0;
    for (int i=0; i<=nums.size(); i++) {
        bitmask ^= i;
    }

    for (int n: nums) {
        bitmask ^= n;
    }
    return bitmask;
}

#include "assert.hpp"

int main() {
    vector<int> nums;

    nums = {3,0,1};
    ASSERT_EQ(missingNumber(nums), 2);

    nums = {0,1};
    ASSERT_EQ(missingNumber(nums), 2);

    nums = {9,6,4,2,3,5,7,0,1};
    ASSERT_EQ(missingNumber(nums), 8);
}