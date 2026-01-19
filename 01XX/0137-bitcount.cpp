#include <vector>
#include <array>
#include <iostream>
using namespace std;

int singleNumber(vector<int>& nums) {
    int result = 0;
    for (int i = 0; i < 32; i++) {
        int sum = 0;
        for (int num : nums) {
            if ((num >> i) & 1) sum++;
        }
        if (sum % 3) result |= (1 << i);
    }
    return result;
}

#include "assert.hpp"

int main() {
    vector<int> nums;
    nums = {2,2,3,2};
    ASSERT_EQ(singleNumber(nums), 3);
    nums = {0,1,0,1,0,1,99};
    ASSERT_EQ(singleNumber(nums), 99);
    nums = {30000,500,100,30000,100,30000,100};
    ASSERT_EQ(singleNumber(nums), 500);
}