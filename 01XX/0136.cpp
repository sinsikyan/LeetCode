#include <vector>
#include <array>
using namespace std;

int singleNumber(vector<int>& nums) {
    int result = 0;
    for (int n : nums) {
        result ^= n;  // XOR accumulates
    }
    return result;
}

#include "assert.hpp"

int main() {
    vector<int> nums;

    nums = {2,2,1};
    ASSERT_EQ(singleNumber(nums), 1);

    nums = {4,1,2,1,2};
    ASSERT_EQ(singleNumber(nums), 4);

    nums = {30000};
    ASSERT_EQ(singleNumber(nums), 30000);
}